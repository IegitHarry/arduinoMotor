// C++ code
//
void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int motorSpeed = map(analogRead(A0), 0, 1023, -100, 100);
  int pwmValue = map(abs(motorSpeed), 0, 100, 0, 255);

  if (motorSpeed > 0) {
    digitalWrite(8, HIGH);
    digitalWrite(7, LOW);
  }
  else if (motorSpeed < 0) {
    digitalWrite(8, LOW);
    digitalWrite(7, HIGH);
  }
  else {
    digitalWrite(8, LOW);
    digitalWrite(7, LOW);
  }

  analogWrite(9, pwmValue);
}
