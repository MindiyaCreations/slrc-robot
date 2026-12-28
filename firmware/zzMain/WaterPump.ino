#define pinWaterPump 24

void setupStepperMotor() {
  pinMode(pinWaterPump, OUTPUT);
  digitalWrite(pinWaterPump, LOW);
}

void waterPump(int i){
  digitalWrite(pinWaterPump, i);
}