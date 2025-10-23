// --- Pin Mapping ---
// Motor Driver 1 (Left motor, BTS7960 #1)
#define LEFT_RPWM 9
#define LEFT_LPWM 10
 
// Motor Driver 2 (Right motor, BTS7960 #2)
#define RIGHT_RPWM 3
#define RIGHT_LPWM 5
 
// JS200XF IR Proximity Sensors (Active LOW)
#define JS_FRONT 6
#define JS_LEFT 4
#define JS_RIGHT 2
 
// ML1 Line Sensors (Active LOW)
#define LINE_LEFT 8
#define LINE_RIGHT 7
 
// --- Constants (tunable) ---
const int SEARCH_SPEED = -200;
const int ATTACK_SPEED = -255;
const int RETREAT_SPEED = -240; // MAYBE 240
const int ARC_OUTER_PWM = -255;
const int ARC_INNER_PWM = -120;
 
const unsigned long ATTACK_BURST_MS = 500;
const unsigned long HOLD_SURGE_MS = 400;
const unsigned long RETREAT_ON_EDGE_MS = 1000;
const unsigned long ARC_MS = 300;
const unsigned long SEARCH_MS = 1000;
 
// --- FSM States ---
enum State {MOBILITY, ATTACK, COUNTER_ARC, RETREAT};
State currentState = MOBILITY;
 
// Timing variables
unsigned long stateStartTime = 0;
 
// --- Helper Functions ---
void setMotors(int leftSpeed, int rightSpeed) {
  // left motor
  if (leftSpeed > 0) {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, leftSpeed);
  } else if (leftSpeed < 0) {
    analogWrite(LEFT_RPWM, -leftSpeed);
    analogWrite(LEFT_LPWM, 0);
  } else {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, 0);
  }
 
  // right motor
  if (rightSpeed > 0) {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, rightSpeed);
  } else if (rightSpeed < 0) {
    analogWrite(RIGHT_RPWM, -rightSpeed);
    analogWrite(RIGHT_LPWM, 0);
  } else {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, 0);
  }
}

bool sweepRight = true;

bool lineDetected() {
  return (digitalRead(LINE_LEFT) == LOW || digitalRead(LINE_RIGHT) == LOW);
}

bool frontOpponent() {
  return (digitalRead(JS_FRONT) == HIGH);
}
 
bool leftOpponent() {
  return (digitalRead(JS_LEFT) == HIGH);
}
 
bool rightOpponent() {
  return (digitalRead(JS_RIGHT) == HIGH);
}
 
// --- Setup ---
void setup() {
  // Motor pins
  pinMode(LEFT_RPWM, OUTPUT);
  pinMode(LEFT_LPWM, OUTPUT);
  pinMode(RIGHT_RPWM, OUTPUT);
  pinMode(RIGHT_LPWM, OUTPUT);
 
  // Sensors
  pinMode(JS_FRONT, INPUT);
  pinMode(JS_LEFT, INPUT);
  pinMode(JS_RIGHT, INPUT);
  pinMode(LINE_LEFT, INPUT);
  pinMode(LINE_RIGHT, INPUT);
 
  Serial.begin(9600);
  Serial.println("Starting robot in 5s...");
  delay(5000);
  Serial.println("Go!");
}
 
// --- FSM Loop ---
void loop() {
  unsigned long now = millis();
 
  // High-priority safety: line detection
  if (lineDetected()) {
    currentState = RETREAT;
    stateStartTime = now;
  
  }
 
  switch (currentState) {

    case MOBILITY:
          // Move slowly forward
          setMotors(SEARCH_SPEED, SEARCH_SPEED);
    
          if (frontOpponent()) {
            currentState = ATTACK;
            stateStartTime = now;
          } else if (leftOpponent()) {
            currentState = COUNTER_ARC;
            stateStartTime = now;
          } else if (rightOpponent()) {
            currentState = COUNTER_ARC;
            stateStartTime = now;
          }
          break;

        case ATTACK:
          setMotors(ATTACK_SPEED, ATTACK_SPEED);
          if (now - stateStartTime >= ATTACK_BURST_MS) {
            currentState = MOBILITY;
          }
          break;
 
    case COUNTER_ARC:
      // If left side triggered, arc left
      if (leftOpponent()) {
        setMotors(ARC_INNER_PWM, ARC_OUTER_PWM);
      }
      // If right side triggered, arc right
      else if (rightOpponent()) {
        setMotors(ARC_OUTER_PWM, ARC_INNER_PWM);
      }
      if (now - stateStartTime >= ARC_MS) {
        currentState = MOBILITY;
        stateStartTime = now;
      }
      break;
 
    case RETREAT:
      setMotors(-RETREAT_SPEED, -RETREAT_SPEED);
      if (now - stateStartTime >= RETREAT_ON_EDGE_MS) {
        currentState = MOBILITY;
      }
      break;
  }
}