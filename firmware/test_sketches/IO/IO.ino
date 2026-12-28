#define LIMIT 35
#define PUSH1 36
#define PUSH2 37
#define SWITCH 38
#define BUZZER 39


void setup() {
  pinMode(LIMIT,INPUT);
  pinMode(PUSH1,INPUT);
  pinMode(PUSH2,INPUT);
  pinMode(SWITCH,INPUT);
  pinMode(BUZZER,OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // digitalWrite(BUZZER,HIGH);
  // delay(1000);
  // digitalWrite(BUZZER,LOW);
  // delay(1000);
  Serial.print(digitalRead(LIMIT));
  Serial.print("\t");
  Serial.print(digitalRead(PUSH1));
  Serial.print("\t");
  Serial.print(digitalRead(PUSH2));
  Serial.print("\t");
  Serial.print(digitalRead(SWITCH));
  Serial.println();
}
