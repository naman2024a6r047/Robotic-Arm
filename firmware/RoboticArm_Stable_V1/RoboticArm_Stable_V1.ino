// 6-servo robotic arm, ESP32 (Arduino-ESP32 core 3.x)
#include <Arduino.h>

const int N = 6, CLAW = 5;
const char* NAME[N]   = {"Base", "Shoulder", "Elbow", "Wrist Roll", "Wrist Pitch", "Claw"};
const int PIN[N]      = {13, 14, 27, 26, 25, 33};
const int HOME_US[N]  = {1406, 1667, 1333, 1750, 1667, 1100};
// Test limits one joint at a time. Narrow any that buzzes or binds.
const int MIN_US[N]   = {600, 1050, 800, 600, 800, 500};
const int MAX_US[N]   = {2400, 1950, 2200, 2400, 2200, 1100};
const float SPEED[N]  = {600, 450, 500, 800, 700, 700};  // us per second

const int CLAW_OPEN = 500;     // if the claw buzzes when open, try 600
const int CLAW_CLOSED = 1100;  // if it buzzes when closed, try 1050

const int JOY_PIN[4] = {34, 35, 36, 39};  // J1 X, J1 Y, J2 X, J2 Y
const int JOY_DIR[4] = {1, 1, 1, 1};      // use -1 to reverse an axis
const int SW_MODE = 32, SW_CLAW = 23;
const int DEADZONE = 300;
const unsigned long TICK_MS = 20;

float pos[N], target[N];
int center[4];
bool armed[4];  // each axis arms on its own once it is centered
int mode = 1;
unsigned long lastTick = 0;
bool ready = false;

struct Button { int pin; bool raw; bool stable; unsigned long changed; };
Button btnMode = {SW_MODE, HIGH, HIGH, 0};
Button btnClaw = {SW_CLAW, HIGH, HIGH, 0};

bool pressed(Button &b) {
  bool r = digitalRead(b.pin);
  if (r != b.raw) { b.raw = r; b.changed = millis(); }
  if (r != b.stable && millis() - b.changed >= 30) {
    b.stable = r;
    return r == LOW;
  }
  return false;
}

void writeServo(int i) {
  uint32_t duty = (uint32_t)(pos[i] * 65536.0f / 20000.0f);
  ledcWrite(PIN[i], duty);
}

void setTarget(int i, float us) {
  target[i] = constrain(us, (float)MIN_US[i], (float)MAX_US[i]);
}

int readADC(int pin) {
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(pin);
  return sum / 8;
}

void disarmSticks() { for (int a = 0; a < 4; a++) armed[a] = false; }

float stick(int a) {  // returns -1..1
  int d = readADC(JOY_PIN[a]) - center[a];
  if (abs(d) <= DEADZONE) { armed[a] = true; return 0; }
  if (!armed[a]) return 0;
  float range = (d > 0 ? 4095 - center[a] : center[a]) - DEADZONE;
  float s = (abs(d) - DEADZONE) / max(range, 1.0f);
  s = min(s, 1.0f);
  return (d > 0 ? s : -s) * JOY_DIR[a];
}

void jog(int i, float s) {
  if (s != 0) setTarget(i, target[i] + s * SPEED[i] * TICK_MS / 1000.0f);
}

void moveClaw(int us) {
  setTarget(CLAW, us);
  Serial.printf("Claw -> %d us\n", (int)target[CLAW]);
}

void printStatus() {
  Serial.printf("Mode %d\n", mode);
  for (int i = 0; i < N; i++)
    Serial.printf("  %-11s %4d us (target %4d)\n", NAME[i], (int)pos[i], (int)target[i]);
  for (int a = 0; a < 4; a++)
    Serial.printf("  axis %d raw %4d center %4d\n", a + 1, readADC(JOY_PIN[a]), center[a]);
  Serial.printf("  SW mode=%d claw=%d (0 = pressed)\n",
                digitalRead(SW_MODE), digitalRead(SW_CLAW));
}

void handleSerial() {
  while (Serial.available()) {
    char c = toupper(Serial.read());
    if (c == 'O') moveClaw(CLAW_OPEN);
    else if (c == 'C') moveClaw(CLAW_CLOSED);
    else if (c == '+') moveClaw((int)target[CLAW] + 50);
    else if (c == '-') moveClaw((int)target[CLAW] - 50);
    else if (c == 'H') {
      for (int i = 0; i < N; i++) setTarget(i, HOME_US[i]);
      disarmSticks();
      Serial.println("Going home");
    } else if (c == 'X') {
      for (int i = 0; i < N; i++) target[i] = pos[i];
      disarmSticks();
      Serial.println("Stopped");
    } else if (c == 'P') printStatus();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(SW_MODE, INPUT_PULLUP);
  pinMode(SW_CLAW, INPUT_PULLUP);
  analogReadResolution(12);

  Serial.println("Keep both joysticks centered...");
  delay(1000);
  for (int a = 0; a < 4; a++) {
    long sum = 0;
    for (int k = 0; k < 100; k++) { sum += readADC(JOY_PIN[a]); delay(2); }
    center[a] = sum / 100;
    if (center[a] < 1000 || center[a] > 3000)
      Serial.printf("WARNING: axis %d center is %d. Check wiring (use 3.3V).\n", a + 1, center[a]);
  }

  for (int i = 0; i < N; i++) {
    pos[i] = target[i] = HOME_US[i];
    if (!ledcAttach(PIN[i], 50, 16)) {
      Serial.printf("PWM failed: %s\n", NAME[i]);
      return;
    }
    writeServo(i);
    delay(400);  // start servos one by one to limit current surge
  }

  btnMode.raw = btnMode.stable = digitalRead(SW_MODE);
  btnClaw.raw = btnClaw.stable = digitalRead(SW_CLAW);
  ready = true;
  Serial.println("READY. O/C claw, +/- nudge claw, H home, X stop, P status");
}

void loop() {
  if (!ready) { delay(100); return; }

  if (pressed(btnMode)) {
    mode = (mode == 1) ? 2 : 1;
    disarmSticks();
    Serial.printf("Mode %d\n", mode);
  }
  if (pressed(btnClaw))
    moveClaw(target[CLAW] > (CLAW_OPEN + CLAW_CLOSED) / 2 ? CLAW_OPEN : CLAW_CLOSED);

  handleSerial();

  if (millis() - lastTick < TICK_MS) return;
  lastTick = millis();

  float x1 = stick(0), y1 = stick(1), x2 = stick(2), y2 = stick(3);
  if (mode == 1) {
    jog(0, x1);  // Base
    jog(1, y1);  // Shoulder
    jog(3, x2);  // Wrist Roll
    jog(2, y2);  // Elbow
  } else {
    jog(3, x1);  // Wrist Roll
    jog(4, y1);  // Wrist Pitch
    jog(2, y2);  // Elbow
  }

  // Ramp every servo toward its target at its own speed
  for (int i = 0; i < N; i++) {
    float step = SPEED[i] * TICK_MS / 1000.0f;
    float d = target[i] - pos[i];
    if (d == 0) continue;
    pos[i] += constrain(d, -step, step);
    writeServo(i);
  }
}
