// ---------------------- Motor Pin Definitions ----------------------
const int RPWM_R = 3;   // Right BTS RPWM
const int LPWM_R = 5;   // Right BTS LPWM
const int RPWM_L = 10;  // Left BTS RPWM
const int LPWM_L = 9;   // Left BTS LPWM

// ---------------------- Sensor Pin Definitions ----------------------
// JSUMO 200 front sensors (Active LOW)
const int JS200_LeftPin   = A0;
const int JS200_CenterPin = A1;
const int JS200_RightPin  = A2;

// ML2 analog sensors
const int ML2_FL = A3;
const int ML2_FR = A4;
const int ML2_BR = A5;
const int ML2_BL = A6;

// Edge detection threshold
const int edgeThreshold = 500;

// ---------------------- Timing ----------------------
const int backupDuration = 350;   // ms
const int turnDuration   = 200;   // ms

void setup() {
  // Motor pins
  pinMode(RPWM_R, OUTPUT);
  pinMode(LPWM_R, OUTPUT);
  pinMode(RPWM_L, OUTPUT);
  pinMode(LPWM_L, OUTPUT);

  // JSUMO sensors
  pinMode(JS200_LeftPin, INPUT);
  pinMode(JS200_CenterPin, INPUT);
  pinMode(JS200_RightPin, INPUT);

  // Initial 5 sec delay before robot starts 
  delay(5000);
}

void loop() {
  // Read JSUMO sensors (Active LOW = opponent detected)
  bool opponentLeft   = digitalRead(JS200_LeftPin)   == LOW;
  bool opponentCenter = digitalRead(JS200_CenterPin) == LOW;
  bool opponentRight  = digitalRead(JS200_RightPin)  == LOW;
  bool opponentDetected = opponentLeft || opponentCenter || opponentRight;

  // Read ML2 analog sensors
  int flValue = analogRead(ML2_FL);
  int frValue = analogRead(ML2_FR);
  int brValue = analogRead(ML2_BR);
  int blValue = analogRead(ML2_BL);

  // White (high value) = danger → back up
  bool edgeFL = flValue > edgeThreshold;
  bool edgeFR = frValue > edgeThreshold;
  bool edgeBR = brValue > edgeThreshold;
  bool edgeBL = blValue > edgeThreshold;

  bool edgeDetected = edgeFL || edgeFR || edgeBR || edgeBL;

  // Edge detected → back up and turn
  if (edgeDetected) {
    stopMotors();
    backward();
    delay(backupDuration);
    stopMotors();
    turnLeft();
    delay(turnDuration);
    stopMotors();
    return;
  }

  // Opponent detected → attack at full speed
  if (opponentDetected) {
    attack();
  } 
  else {
    // No opponent → searching mode
    forward();
    delay(200);
    turnRight();
    delay(200);
  }
}

// ---------------------- Motor Control Functions ----------------------
void stopMotors() {
  analogWrite(RPWM_R, 0);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_L, 0);
}

void forward() {
  analogWrite(RPWM_R, 0);
  analogWrite(LPWM_R, 150);
  analogWrite(RPWM_L, 150);
  analogWrite(LPWM_L, 0);
}

void backward() {
  analogWrite(RPWM_R, 150);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_L, 150);
}

void attack() {
  analogWrite(RPWM_R, 0);
  analogWrite(LPWM_R, 255);
  analogWrite(RPWM_L, 255);
  analogWrite(LPWM_L, 0);
}

void turnLeft() {
  analogWrite(RPWM_R, 0);
  analogWrite(LPWM_R, 180);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_L, 0);
}

void turnRight() {
  analogWrite(RPWM_R, 0);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_L, 180);
  analogWrite(LPWM_L, 0);
}