// ---------------------- IR Opponent Sensors ----------------------
const int FRONT_IR_PIN = 6;
const int LEFT_IR_PIN  = 2;
const int RIGHT_IR_PIN = 4;

// ---------------------- Line Sensors ----------------------
const int LINE_RIGHT = 7;
const int LINE_LEFT  = 8;

void setup() {
  // Start Serial Communication
  Serial.begin(9600);

  // Set all sensor pins as INPUT
  pinMode(FRONT_IR_PIN, INPUT);
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);
  pinMode(LINE_RIGHT, INPUT);
  pinMode(LINE_LEFT, INPUT);
}

void loop() {
  // Read digital values
  int frontIR  = digitalRead(FRONT_IR_PIN);
  int leftIR   = digitalRead(LEFT_IR_PIN);
  int rightIR  = digitalRead(RIGHT_IR_PIN);
  int lineRight = digitalRead(LINE_RIGHT);
  int lineLeft  = digitalRead(LINE_LEFT);

  // Print them to Serial
  Serial.print("Front IR: ");
  Serial.print(frontIR);
  Serial.print(" | Left IR: ");
  Serial.print(leftIR);
  Serial.print(" | Right IR: ");
  Serial.print(rightIR);
  Serial.print(" | Line Right: ");
  Serial.print(lineRight);
  Serial.print(" | Line Left: ");
  Serial.println(lineLeft);

  delay(200); // small delay to make output readable
}
