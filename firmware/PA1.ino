#include <Arduino.h>
#include <Wire.h>
#include <U8x8lib.h>
#include <hardware/gpio.h>
#include <hardware/watchdog.h>

constexpr int sda = 4, scl = 5;
constexpr int encA = 6, encB = 7, encButton = 8;
constexpr int outSwitch = 9, outArm = 10, regAlert = 11, armLatched = 12;
constexpr uint8_t mp = 0x60, ina = 0x40;
constexpr uint8_t vLow = 0x00, vHigh = 0x01, vGo = 0x02, iLimit = 0x03;
constexpr uint8_t control = 0x04, statusReg = 0x09, eventsReg = 0x0A, maskReg = 0x0B;
constexpr uint8_t pg = 0x80, tempFlags = 0x60, cc = 0x10, badEvents = 0xC8;
// PG rising and normal CC transitions must not clear the hardware arm latch.
constexpr uint8_t alertMask = 0x05;
constexpr uint16_t inaConfig = 0x4327;
constexpr int minV = 100, maxV = 2000;      // centivolts
constexpr int maxI = 60;                   // 50 mA counts
constexpr int powerBudgetW = 32;
constexpr uint8_t switchTrip = 1, latchTrip = 2, regTrip = 4;

U8X8_SSD1309_128X64_NONAME0_HW_I2C screen;
uint8_t screenAddr = 0, oledMisses = 0;
char previous[8][17] = {};

int setV = 500;                    // hundredths of a volt
int setI = 2;                      // 50 mA per count
int appliedV = -1, appliedI = -1;
int postMillivolts = 0, postMilliamps = 0;
uint32_t lastReading = 0, changedV = 0, configuredAt = 0;
uint32_t lastPower = 0, lastScreen = 0, lastProbe = 0;
uint32_t requestedAt = 0, switchChanged = 0, armTime = 0;
bool haveReading = false, ramping = false, editingCurrent = false;
bool configured = false, switchClosed = false, sawOff = false, requested = false;
bool verifiedOn = false, constantCurrent = false;
const char *fault = nullptr;
const char *waitText = "TURN SW OFF";

volatile bool armHigh = false;
volatile uint8_t tripBits = 0;
volatile int encoderSteps = 0;
volatile int8_t encoderEdges = 0;
volatile uint8_t encoderState = 0;

uint8_t readEncoderPins() {
  return (gpio_get_all() >> encA) & 3;
}

void encoderChanged() {
  static const int8_t dir[] = {0, 1, -1, 0, -1, 0, 0, 1,
                               1, 0, 0, -1, 0, -1, 1, 0};
  uint8_t next = readEncoderPins();
  uint8_t before = encoderState;
  encoderState = next;
  if ((before ^ next) == 3) encoderEdges = 0;
  int edges = encoderEdges + dir[before * 4 + next];
  // This EC11 has two detents per electrical cycle.
  if ((next == 0 || next == 3) && abs(edges) >= 2) {
    int steps = encoderSteps + (edges > 0 ? 1 : -1);
    if (steps >= -48 && steps <= 48) encoderSteps = steps;
    edges = 0;
  }
  encoderEdges = edges;
}

void cutArm(uint8_t reason) {
  if (!armHigh) return;
  gpio_put(outArm, false);
  armHigh = false;
  tripBits = tripBits | reason;
}

void switchOpened() { cutArm(switchTrip); }
void latchFell() { cutArm(latchTrip); }
void alertFell() { cutArm(regTrip); }

void dropOutput() {
  gpio_put(outArm, false);
  armHigh = false;
  verifiedOn = false;
}

void trip(const char *why) {
  dropOutput();
  requested = false;
  sawOff = false;
  fault = why;
}

bool oledAnswers(uint8_t address) {
  Wire.beginTransmission(address);
  Wire.write(0x00);
  Wire.write(0xE3);  // SSD1309 NOP; keeps the probe on the hardware bus.
  return Wire.endTransmission() == 0;
}

bool readBytes(uint8_t device, uint8_t reg, uint8_t *data, size_t count) {
  Wire.beginTransmission(device);
  Wire.write(reg);
  if (Wire.endTransmission(false) || Wire.requestFrom(device, count) != count) return false;
  for (size_t i = 0; i < count; i++) data[i] = static_cast<uint8_t>(Wire.read());
  return true;
}

bool readMP(uint8_t reg, uint8_t &value) {
  return readBytes(mp, reg, &value, 1);
}

bool readINA(uint8_t reg, uint16_t &value) {
  uint8_t data[2];
  if (!readBytes(ina, reg, data, sizeof(data))) return false;
  value = (uint16_t(data[0]) << 8) | data[1];
  return true;
}

bool writeMP(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(mp);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool writeINA(uint8_t reg, uint16_t value) {
  Wire.beginTransmission(ina);
  Wire.write(reg);
  Wire.write(uint8_t(value >> 8));
  Wire.write(uint8_t(value));
  return Wire.endTransmission() == 0;
}

bool setupChips() {
  uint8_t maker, part, variant, mask;
  uint16_t ti, die, cfg;
  if (!readMP(0x27, maker) || maker != 0x09 || !readMP(0x28, part) || part != 0x58
      || !readMP(0x0C, variant) || variant != 0x00) return false;
  if (!readINA(0xFE, ti) || ti != 0x5449 || !readINA(0xFF, die) || (die >> 4) != 0x226) return false;
  if (!writeINA(0x00, inaConfig) || !readINA(0x00, cfg) || cfg != inaConfig) return false;
  if (!writeMP(maskReg, alertMask) || !readMP(maskReg, mask) || (mask & 31) != alertMask) return false;
  if (!writeMP(eventsReg, 0xFF)) return false;
  appliedI = -1;
  appliedV = -1;
  ramping = false;
  haveReading = false;
  configuredAt = millis();
  return true;
}

bool samplePosts() {
  uint16_t flags, shunt, bus, cfg;
  if (!readINA(0x00, cfg) || cfg != inaConfig || !readINA(0x06, flags)) return false;
  if (!(flags & 0x08)) return true;
  if (!readINA(0x01, shunt) || !readINA(0x02, bus) || bus > 0x7FFF) return false;
  postMillivolts = (int32_t(bus) * 125 + 50) / 100;
  // 2.5 uV per count across the board's 10 mOhm shunt = 0.25 mA/count.
  int current = static_cast<int16_t>(shunt);
  postMilliamps = (current + (current < 0 ? -2 : 2)) / 4;
  haveReading = true;
  lastReading = millis();
  return true;
}

int maxLimit(int centivolts) {
  // Keep some margin below the 15 V input power budget until loaded tests.
  return min(maxI, powerBudgetW * 2000 / centivolts);
}

bool setLimit(int limit) {
  uint8_t check;
  if (!writeMP(iLimit, limit) || !readMP(iLimit, check) || (check & 0x7F) != limit) return false;
  appliedI = limit;
  return true;
}

bool setVoltage(int voltage, uint8_t go) {
  uint8_t lo, hi;
  if (!writeMP(vLow, voltage & 7) || !writeMP(vHigh, voltage >> 3)
      || !readMP(vLow, lo) || !readMP(vHigh, hi) || ((hi << 3) | (lo & 7)) != voltage
      || !writeMP(vGo, (go & 2) | 1)) return false;
  appliedV = voltage;
  changedV = millis();
  ramping = true;
  return true;
}

void pollInputs(uint32_t now) {
  noInterrupts();
  uint8_t event = tripBits;
  tripBits = 0;
  int steps = encoderSteps;
  encoderSteps = 0;
  interrupts();
  if (event & regTrip) trip("REG ALERT");
  else if (event & latchTrip) trip("ARM LATCH LOST");
  else if (event & switchTrip) {
    dropOutput();
    requested = false;
    sawOff = false;
  }

  bool closed = digitalRead(outSwitch) == LOW;
  if (closed != switchClosed) {
    switchClosed = closed;
    switchChanged = now;
  }
  if (!closed) {
    dropOutput();
    requested = false;
    if (!sawOff && now - switchChanged >= 100) {
      sawOff = true;
      if (fault) configured = false;
      fault = nullptr;
    }
  } else if (sawOff && !fault && now - switchChanged >= 50) {
    requested = true;
    sawOff = false;
    requestedAt = now;
    waitText = "SETTING OUTPUT";
  }

  static bool rawButton = false, pressed = false;
  static uint32_t buttonChanged = 0, lastTurn = 0;
  bool down = digitalRead(encButton) == LOW;
  if (down != rawButton) {
    rawButton = down;
    buttonChanged = now;
  }
  if (now - buttonChanged >= 22 && pressed != down) {
    pressed = down;
    if (pressed) editingCurrent = !editingCurrent;
  }

  if (!steps) return;
  if (editingCurrent) setI = constrain(setI + steps, 1, maxLimit(setV));
  else {
    uint32_t gap = now - lastTurn;
    int step = 1;
    if (lastTurn && gap < 70) step = 50;
    else if (lastTurn && gap < 145) step = 10;
    setV = constrain(setV + steps * step, minV, maxV);
    setI = min(setI, maxLimit(setV));
  }
  lastTurn = now;
}

void powerError(const char *why) {
  if (requested || armHigh) trip(why);
  configured = false;
  haveReading = false;
  waitText = why;
}

bool checkLiveOutput(uint32_t now, bool fresh, uint8_t status) {
  const char *problem = nullptr;
  bool stable = !ramping;
  uint32_t sinceChange = now - changedV;
  if (!fresh) problem = "METER TIMEOUT";
  else if (now - armTime >= 20 && !digitalRead(armLatched)) problem = "ARM LATCH LOST";
  else if (stable && !(status & pg) && !constantCurrent && sinceChange > 150) problem = "REG NOT READY";
  else if (postMillivolts > 20500 || postMilliamps < -150) problem = "OUTPUT FAULT";
  else if (stable && sinceChange > 300 && postMillivolts > appliedV * 10 + max(300, appliedV / 2)) {
    problem = "OUTPUT FAULT";
  }
  if (problem) {
    trip(problem);
    return false;
  }
  verifiedOn = digitalRead(armLatched) && !digitalRead(outSwitch);
  return true;
}

void tryArm(uint32_t now, bool fresh, uint8_t status) {
  if (!screenAddr) waitText = "CHECK OLED";
  else if (!fresh) waitText = "WAITING METER";
  else if (postMillivolts > 300) waitText = "POSTS NOT LOW";
  else if (!(status & pg) || constantCurrent) waitText = "WAITING REG";
  else if (appliedV != setV || appliedI != min(setI, maxLimit(setV))
           || now - configuredAt < 90 || now - changedV < 100) {
    waitText = "SETTING OUTPUT";
  } else if (!oledAnswers(screenAddr)) {
    screenAddr = 0;
    oledMisses = 0;
    waitText = "CHECK OLED";
  } else {
    noInterrupts();
    if (!tripBits && !gpio_get(outSwitch) && gpio_get(regAlert)) {
      armTime = millis();
      armHigh = true;
      gpio_put(outArm, true);
    }
    interrupts();
  }
}

void updatePower(uint32_t now) {
  if (fault) {
    if (!samplePosts()) haveReading = false;
    return;
  }
  if (requested && !armHigh && now - requestedAt > 1800) {
    trip(waitText);
    return;
  }
  if (!configured) {
    if (now - lastProbe < 180) return;
    lastProbe = now;
    configured = setupChips();
    if (!configured) {
      waitText = "CHECK I2C";
      return;
    }
  }

  uint8_t status, events, go, ctl, mask, lo, hi, limit;
  if (!readMP(statusReg, status) || !readMP(eventsReg, events) || !readMP(vGo, go)
      || !readMP(control, ctl) || !readMP(maskReg, mask) || !readMP(vLow, lo)
      || !readMP(vHigh, hi) || !readMP(iLimit, limit) || !samplePosts()) {
    powerError("CHECK I2C");
    return;
  }
  now = millis();
  bool fresh = haveReading && now - lastReading <= 120;
  constantCurrent = status & cc;
  if (!(ctl & 0x80) || (mask & 31) != alertMask
      || (appliedI >= 0 && (limit & 0x7F) != appliedI)
      || (appliedV >= 0 && ((hi << 3) | (lo & 7)) != appliedV)) {
    powerError("CONFIG LOST");
    return;
  }
  if ((status & tempFlags) || (events & badEvents) || digitalRead(regAlert) == LOW) {
    powerError((status & tempFlags) ? "REG HOT" : "REG FAULT");
    return;
  }
  if (ramping && !(go & 1)) ramping = false;
  if ((go & 1) && now - changedV > 250) {
    powerError("V SET TIMEOUT");
    return;
  }

  if (armHigh && !checkLiveOutput(now, fresh, status)) return;

  if (ramping || (go & 1)) return;
  int safeLimit = min(setI, maxLimit(max(appliedV, setV)));
  int nextLimit = safeLimit;
  if (appliedI >= 0 && (armHigh || constantCurrent)) {
    nextLimit = constrain(safeLimit, appliedI - 1, appliedI + 1);
  }
  if (nextLimit != appliedI && !setLimit(nextLimit)) {
    powerError("I SET FAILED");
    return;
  }
  if (appliedI <= safeLimit && appliedV != setV) {
    if (!setVoltage(setV, go)) powerError("V SET FAILED");
    return;
  }

  if (requested && !armHigh) tryArm(now, fresh, status);
}

void screenLine(int y, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16.16s", text);
  if (!strcmp(line, previous[y])) return;
  screen.drawString(0, y, line);
  memcpy(previous[y], line, sizeof(line));
}

void updateScreen(uint32_t now) {
  if (!screenAddr) {
    if (oledAnswers(0x3C)) screenAddr = 0x3C;
    else if (oledAnswers(0x3D)) screenAddr = 0x3D;
    if (!screenAddr) return;
    screen.setI2CAddress(screenAddr << 1);
    screen.setBusClock(100000);
    screen.begin();
    screen.setFont(u8x8_font_chroma48medium8_r);
    screen.setContrast(100);
    memset(previous, 0, sizeof(previous));
  } else if (!oledAnswers(screenAddr)) {
    // A single drop on the display cable should not cut a running test.
    if (++oledMisses < 2) return;
    screenAddr = 0;
    oledMisses = 0;
    if (requested || armHigh) trip("OLED LOST");
    return;
  }
  oledMisses = 0;

  char text[24];
  snprintf(text, sizeof(text), "%c SET %2d.%02d V", editingCurrent ? ' ' : '>', setV / 100, setV % 100);
  screenLine(0, text);
  snprintf(text, sizeof(text), "%c LIM %2d.%02d A", editingCurrent ? '>' : ' ', setI / 20, setI % 20 * 5);
  screenLine(1, text);
  if (haveReading && now - lastReading <= 120) {
    snprintf(text, sizeof(text), "  V   %2d.%02d V", postMillivolts / 1000, postMillivolts / 10 % 100);
    screenLine(3, text);
    int ma = abs(postMilliamps);
    snprintf(text, sizeof(text), "  I  %c%d.%03d A", postMilliamps < 0 ? '-' : ' ', ma / 1000, ma % 1000);
    screenLine(4, text);
  } else {
    screenLine(3, "  V      -- V");
    screenLine(4, "  I      -- A");
  }
  bool on = verifiedOn && armHigh;
  screenLine(6, on ? (constantCurrent ? "OUT ON  CC" : "OUT ON  CV") : "OUT OFF");
  const char *message = "";
  if (fault) message = fault;
  else if (requested && !on) message = waitText;
  else if (!on && !sawOff) message = "TURN SW OFF";
  else if (!configured) message = waitText;
  screenLine(7, message);
}

void setup() {
  digitalWrite(outArm, LOW);
  pinMode(outArm, OUTPUT);
  gpio_put(outArm, false);
  pinMode(encA, INPUT_PULLUP);
  pinMode(encB, INPUT_PULLUP);
  pinMode(encButton, INPUT_PULLUP);
  pinMode(outSwitch, INPUT_PULLUP);
  pinMode(regAlert, INPUT_PULLUP);
  pinMode(armLatched, INPUT_PULLDOWN);
  encoderState = readEncoderPins();
  switchClosed = digitalRead(outSwitch) == LOW;
  switchChanged = millis();
  attachInterrupt(digitalPinToInterrupt(encA), encoderChanged, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encB), encoderChanged, CHANGE);
  attachInterrupt(digitalPinToInterrupt(outSwitch), switchOpened, RISING);
  attachInterrupt(digitalPinToInterrupt(regAlert), alertFell, FALLING);
  attachInterrupt(digitalPinToInterrupt(armLatched), latchFell, FALLING);
  Wire.setSDA(sda);
  Wire.setSCL(scl);
  Wire.begin();
  Wire.setClock(100000);
  Wire.setTimeout(8, true);
  watchdog_enable(500, false);
}

void loop() {
  watchdog_update();
  uint32_t now = millis();
  pollInputs(now);
  if (now - lastPower >= 20) {
    lastPower = now;
    updatePower(now);
  }
  if (now - lastScreen >= 130) {
    lastScreen = now;
    updateScreen(millis());
  }
  delay(1);
}
