// ---------------------- Motor Pins ----------------------
const int L_RPWM = 10;   // Right forward
const int L_LPWM = 9;  // Right backward
const int R_RPWM = 5;   // Left forward
const int R_LPWM = 3;   // Left backward

// ---------------------- IR Opponent Sensors ----------------------
const int FRONT_IR_PIN = 6;
const int LEFT_IR_PIN  = 2;
const int RIGHT_IR_PIN = 4;

// ---------------------- Line Sensors ----------------------
const int LINE_RIGHT = 7;
const int LINE_LEFT  = 8;

// ---------------------- Variables ----------------------
int lastSeenDir = 0; // -1 = left, 0 = none, 1 = right
unsigned long startTime = 0;

const int SEARCH_SPEED  = 220;
const int ATTACK_SPEED  = 255;
const int RETREAT_SPEED = 240;
const unsigned long START_DURATION = 1500; // 1.5 sec

// ---------------------- States ----------------------
enum RobotState {
  STATE_STARTUP,
  STATE_LINE,
  STATE_ATTACK,
  STATE_FOLLOW,
  STATE_SEARCH
};

RobotState currentState = STATE_STARTUP;

// ========================================================
// Setup
// ========================================================
void setup() {
  pinMode(R_RPWM, OUTPUT);
  pinMode(R_LPWM, OUTPUT);
  pinMode(L_RPWM, OUTPUT);
  pinMode(L_LPWM, OUTPUT);

  pinMode(FRONT_IR_PIN, INPUT);
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);

  pinMode(LINE_RIGHT, INPUT);
  pinMode(LINE_LEFT, INPUT);

  Serial.begin(9600);
  delay(5000); // startup delay before fight

  startTime = millis();
  forward();  // initial forward
}

// ========================================================
// Main Loop
// ========================================================
void loop() {
  unsigned long now = millis();

  // Read sensors
  // int rightLine = !digitalRead(LINE_RIGHT);
  // int leftLine  = !digitalRead(LINE_LEFT);
  int rightLine = !digitalRead(LINE_RIGHT);
  int leftLine  = !digitalRead(LINE_LEFT);
  int frontIR   = digitalRead(FRONT_IR_PIN);
  int leftIR    = digitalRead(LEFT_IR_PIN);
  int rightIR   = digitalRead(RIGHT_IR_PIN);

  switch (currentState) {
    // ---------------- Startup Phase ----------------
    case STATE_STARTUP:
      if (now - startTime < START_DURATION) {
        forward();
        if (frontIR == 1) {
          currentState = STATE_ATTACK;
        } else if (rightIR == 1) {
          lastSeenDir = 1;
          currentState = STATE_FOLLOW;
        } else if (leftIR == 1) {
          lastSeenDir = -1;
          currentState = STATE_FOLLOW;
        }
      } else {
        stopAll();
        currentState = STATE_SEARCH;
      }
      break;

    // ---------------- Line Sensor Priority ----------------
    case STATE_LINE:
      if (rightLine && leftLine) {
        backward();
        delay(200);
        follow(lastSeenDir);
      } else if (rightLine) {
        backwardL1();
      } else if (leftLine) {
        backwardR1();
      } else {
        currentState = STATE_SEARCH;
      }
      break;

    // ---------------- Attack when enemy in front ----------------
    case STATE_ATTACK:
      attack();
      if (!frontIR) {
        currentState = STATE_SEARCH;
      }
      break;

    // ---------------- Follow enemy on left/right ----------------
    case STATE_FOLLOW:
      if (rightLine || leftLine) {
        currentState = STATE_LINE;
      } else if (rightIR == 1) {
        follow(1);
        lastSeenDir = -1;
      } else if (leftIR == 1) {
        follow(-1);
        lastSeenDir = 1;
      } else {
        currentState = STATE_SEARCH;
      }
      break;

    // ---------------- Search when no enemy detected ----------------
    case STATE_SEARCH:
      if (frontIR == 1) {
        currentState = STATE_ATTACK;
      } else if (rightIR == 1 || leftIR == 1) {
        currentState = STATE_FOLLOW;
      } else if (rightLine || leftLine) {
        currentState = STATE_LINE;
      } else {
        // Continue searching in last seen direction
        if (lastSeenDir == 1) arcRight();
        else arcLeft();
      }
      break;
  }
}

// ========================================================
// Motor Control Functions
// ========================================================
void stopAll() {
  digitalWrite(R_RPWM, LOW);
  digitalWrite(R_LPWM, LOW);
  digitalWrite(L_RPWM, LOW);
  digitalWrite(L_LPWM, LOW);
}

void attack() { forward(); }

void backwardR1() {
  backward();
  delay(200);
  lastSeenDir = -1;
  follow(-1);
}

void backwardL1() {
  backward();
  delay(200);
  lastSeenDir = 1;
  follow(1);
}

void left() {
  analogWrite(R_RPWM, 150);
  digitalWrite(R_LPWM, LOW);
  digitalWrite(L_RPWM, LOW);
  analogWrite(L_LPWM, 150);
}

void right() {
  digitalWrite(R_RPWM, LOW);
  analogWrite(R_LPWM, 150);
  analogWrite(L_RPWM, 150);
  digitalWrite(L_LPWM, LOW);
}

// ========================================================
// New Functions
// ========================================================
void follow(int dir) {
  if (dir == 1) {      // enemy on right
    left();            // turn left instead
  } else if (dir == -1) { // enemy on left
    right();           // turn right instead
  }
}

// Arc left: left wheel half speed, right wheel full
void arcLeft() {
  digitalWrite(R_RPWM, LOW);
  analogWrite(R_LPWM, SEARCH_SPEED/2);
  digitalWrite(L_RPWM, LOW);
  analogWrite(L_LPWM, SEARCH_SPEED);
}

// Arc right: right wheel half speed, left wheel full
void arcRight() {
  digitalWrite(R_RPWM, LOW);
  analogWrite(R_LPWM, SEARCH_SPEED);
  digitalWrite(L_RPWM, LOW);
  analogWrite(L_LPWM, SEARCH_SPEED/2);
}

void backward() {
  digitalWrite(R_RPWM, HIGH);
  digitalWrite(R_LPWM, LOW);
  digitalWrite(L_RPWM, HIGH);
  digitalWrite(L_LPWM, LOW);
}

void forward() {
  digitalWrite(R_RPWM, LOW);
  digitalWrite(R_LPWM, HIGH);
  digitalWrite(L_RPWM, LOW);
  digitalWrite(L_LPWM, HIGH);
}