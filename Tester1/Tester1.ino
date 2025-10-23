// ====================== Sensor Test Code ======================
// This code only prints IR sensors + line sensors to Serial Monitor
// ===============================================================

// ---------------------- IR Opponent Sensors ----------------------
const int FRONT_IR_PIN = 6;
const int LEFT_IR_PIN  = 4;
const int RIGHT_IR_PIN = 2;

// ---------------------- Line Sensors ----------------------
const int LINE_RIGHT  = 7;
const int LINE_RIGHT2 = 11;  // not used
const int LINE_LEFT   = 8;
const int LINE_LEFT2  = 12;  // not used

void setup() {
  // IR sensors
  pinMode(FRONT_IR_PIN, INPUT);
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);

  // Line sensors
  pinMode(LINE_RIGHT, INPUT);
  pinMode(LINE_LEFT, INPUT);

  Serial.begin(9600);
  delay(2000); // startup delay
  Serial.println("=== Sensor Test Started ===");
}

void loop() {
  // Read sensors
  int frontIR = digitalRead(FRONT_IR_PIN);
  int leftIR  = digitalRead(LEFT_IR_PIN);
  int rightIR = digitalRead(RIGHT_IR_PIN);

  int rightLine = !digitalRead(LINE_RIGHT);
  int leftLine  = !digitalRead(LINE_LEFT);

  // Print values
  Serial.print("Front IR: "); Serial.print(frontIR);
  Serial.print(" | Left IR: "); Serial.print(leftIR);
  Serial.print(" | Right IR: "); Serial.print(rightIR);
  Serial.print(" | Line L: "); Serial.print(leftLine);
  Serial.print(" | Line R: "); Serial.println(rightLine);

  delay(200); // slow down printing
}