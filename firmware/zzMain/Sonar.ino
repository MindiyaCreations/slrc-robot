#define pinSonarRTrig 31
#define pinSonarREcho 30
#define pinSonarLTrig 29
#define pinSonarLEcho 28

void setupSonarSensors() {
  pinMode(pinSonarRTrig, OUTPUT);
  pinMode(pinSonarREcho, INPUT);
  pinMode(pinSonarLTrig, OUTPUT);
  pinMode(pinSonarLEcho, INPUT);
}

float getSonarDistance(int isLeft) {
  int trigPin = pinSonarRTrig;
  int echoPin = pinSonarREcho;
  if(isLeft){
    trigPin = pinSonarLTrig;
    echoPin = pinSonarLEcho;
  }

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  float dis = (pulseIn(echoPin, HIGH, 1750) * .0343) / 2;

  if(dis < 2)
    return 26;
  return dis;
}