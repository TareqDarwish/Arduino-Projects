// --- Pin Mapping ---
// Motor Driver 1 (Left motor, BTS7960 #1)
#define LEFT_RPWM 10
#define LEFT_LPWM 9

// Motor Driver 2 (Right motor, BTS7960 #2)
#define RIGHT_RPWM 5
#define RIGHT_LPWM 3

// JS200XF IR Proximity Sensors (Active LOW)
#define JS_FRONT 6
#define JS_LEFT  4
#define JS_RIGHT 2

// ML2 Line Sensors (Active HIGH = black)
#define LINE_FL 8
#define LINE_FR 7

// --- Constants ---
const int SEARCH_SPEED = 200;
const int ATTACK_SPEED = 255;
const int RETREAT_SPEED = 200;
const int ARC_OUTER_PWM = 255;
const int ARC_INNER_PWM = 120;

const unsigned long OPENING_SURGE_MS = 2500;
const unsigned long ATTACK_BURST_MS = 500;
const unsigned long RETREAT_ON_EDGE_MS = 500;
const unsigned long ARC_MS = 200;
const unsigned long SWEEP_MS = 1500;

// --- FSM States ---
enum State {OPENING_SURGE, SEARCH, ATTACK, COUNTER_ARC, RETREAT};
State currentState = OPENING_SURGE;

// Timing
unsigned long stateStartTime = 0;
bool sweepRight = true;

// --- Helper Functions ---
void setMotors(int leftSpeed, int rightSpeed) {
  // Left motor
  if (leftSpeed > 0) {
    analogWrite(LEFT_RPWM, leftSpeed);
    analogWrite(LEFT_LPWM, 0);
  } else if (leftSpeed < 0) {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, -leftSpeed);
  } else {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, 0);
  }

  // Right motor
  if (rightSpeed > 0) {
    analogWrite(RIGHT_RPWM, rightSpeed);
    analogWrite(RIGHT_LPWM, 0);
  } else if (rightSpeed < 0) {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, -rightSpeed);
  } else {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, 0);
  }
}

// Sensor helpers
bool edgeDetected() {
  return digitalRead(LINE_FL) == HIGH || digitalRead(LINE_FR) == HIGH;
}

bool frontOpponent() { return digitalRead(JS_FRONT) == LOW; }
bool leftOpponent()  { return digitalRead(JS_LEFT) == LOW; }
bool rightOpponent() { return digitalRead(JS_RIGHT) == LOW; }

// --- Setup ---
void setup() {
  pinMode(LEFT_RPWM, OUTPUT);
  pinMode(LEFT_LPWM, OUTPUT);
  pinMode(RIGHT_RPWM, OUTPUT);
  pinMode(RIGHT_LPWM, OUTPUT);

  pinMode(JS_FRONT, INPUT);
  pinMode(JS_LEFT, INPUT);
  pinMode(JS_RIGHT, INPUT);

  pinMode(LINE_FL, INPUT);
  pinMode(LINE_FR, INPUT);

  Serial.begin(9600);
  Serial.println("Starting in 5s...");
  delay(5000);

  stateStartTime = millis();
}

// --- FSM Loop ---
void loop() {
  unsigned long now = millis();

  // Emergency retreat if edge detected
  if (edgeDetected()) {
    currentState = RETREAT;
    stateStartTime = now;
  }

  switch (currentState) {

    case OPENING_SURGE:
      setMotors(ATTACK_SPEED, ATTACK_SPEED);
      if (frontOpponent()) {
        currentState = ATTACK;
        stateStartTime = now;
      } else if (leftOpponent() || rightOpponent()) {
        currentState = COUNTER_ARC;
        stateStartTime = now;
      } else if (now - stateStartTime >= OPENING_SURGE_MS) {
        currentState = SEARCH;
        stateStartTime = now;
      }
      break;

    case SEARCH:
      if (frontOpponent()) {
        currentState = ATTACK;
        stateStartTime = now;
      } else if (leftOpponent() || rightOpponent()) {
        currentState = COUNTER_ARC;
        stateStartTime = now;
      }

      // Sweep motion
      if (sweepRight) {
        setMotors(ARC_INNER_PWM, ARC_OUTER_PWM);
      } else {
        setMotors(ARC_OUTER_PWM, ARC_INNER_PWM);
      }

      if (now - stateStartTime >= SWEEP_MS) {
        sweepRight = !sweepRight;
        stateStartTime = now;
      }
      break;

    case ATTACK:
      setMotors(ATTACK_SPEED, ATTACK_SPEED);
      if (!frontOpponent() && (now - stateStartTime >= ATTACK_BURST_MS)) {
        currentState = SEARCH;
        stateStartTime = now;
      }
      break;

    case COUNTER_ARC:
      if (leftOpponent()) setMotors(ARC_INNER_PWM, ARC_OUTER_PWM);
      if (rightOpponent()) setMotors(ARC_OUTER_PWM, ARC_INNER_PWM);
      if (now - stateStartTime >= ARC_MS) {
        currentState = SEARCH;
        stateStartTime = now;
      }
      break;

    case RETREAT:
      setMotors(-RETREAT_SPEED, -RETREAT_SPEED);
      if (now - stateStartTime >= RETREAT_ON_EDGE_MS) {
        currentState = SEARCH;
        stateStartTime = now;
      }
      break;
  }
}