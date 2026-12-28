#define pinPush1 36
#define pinPush2 37
#define pinSwitch 38
#define pinBuzzer 39

void setupIO() {
  pinMode(pinPush1,INPUT);
  pinMode(pinPush2,INPUT);
  pinMode(pinSwitch,INPUT);
  pinMode(pinBuzzer,OUTPUT);
}

int getInputVal(int id){
  if(id == 0)return digitalRead(pinPush1);
  if(id == 1)return digitalRead(pinPush2);
  return digitalRead(pinSwitch);
}

void setBuzzer(int val){
  digitalWrite(pinBuzzer,val);
}