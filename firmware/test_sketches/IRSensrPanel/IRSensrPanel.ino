void setup() {
  Serial.begin(9600);
  pinMode(A0, INPUT);
  pinMode(A2, INPUT);
  pinMode(A4, INPUT);
  pinMode(A6, INPUT);
  pinMode(A8, INPUT);
  pinMode(A10, INPUT);
  pinMode(A12, INPUT);
  pinMode(A14, INPUT);
}

void loop() {
  Serial.print(analogRead(A0));
  Serial.print("\t");
  Serial.print(analogRead(A2));
  Serial.print("\t");
  Serial.print(analogRead(A4));
  Serial.print("\t");
  Serial.print(analogRead(A6));
  Serial.print("\t");
  Serial.print(analogRead(A8));
  Serial.print("\t");
  Serial.print(analogRead(A10));
  Serial.print("\t");
  Serial.print(analogRead(A12));
  Serial.print("\t");
  Serial.print(analogRead(A14));
  Serial.print("\t");
  Serial.println();
  delay(100);
}
