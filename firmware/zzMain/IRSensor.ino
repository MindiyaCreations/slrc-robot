#define pinRightBackIR 2
#define pinLeftBackIR 4
#define pinRightFrontIR 3
#define pinLeftFrontIR 5

int Tres = 1010;
unsigned int IRSensorValues[8];
long sensors_average;
int sensors_sum;

unsigned int pinIRSensor[] = {  // IR sensors pin numbers. from left to right order.
  54, 56, 58, 60, 62, 64, 66, 68
};

void setupIRSensor() {
  pinMode(pinIRSensor[0], INPUT);
  pinMode(pinIRSensor[1], INPUT);
  pinMode(pinIRSensor[2], INPUT);
  pinMode(pinIRSensor[3], INPUT);
  pinMode(pinIRSensor[4], INPUT);
  pinMode(pinIRSensor[5], INPUT);
  pinMode(pinIRSensor[6], INPUT);
  pinMode(pinIRSensor[7], INPUT);

  pinMode(pinRightBackIR,INPUT);
  pinMode(pinLeftBackIR,INPUT);
  pinMode(pinRightFrontIR,INPUT);
  pinMode(pinLeftFrontIR,INPUT);
}

void IRSensorsRead() {

  sensors_average = 0;
  sensors_sum = 0;

  sensor_error = 0;

  for (int i = 0; i < 8; i++) {
    // Serial.print(analogRead(pinIRSensor[i]));
    // Serial.print(" ");
    int val = 0;
    for(int j = 0;j<3;j++){
      val += analogRead(pinIRSensor[i]);
    }
    val /= 3;
    if (val >= Tres) {
      IRSensorValues[i] = 0;
    } else {
      //0 = -3
      // 1 = -2
      // 2 = -1
      // 3 = 0
      // 4 = 0
      // 5 = 1
      // 6 = 2
      // 7 = 3
      if (i < 3) sensor_error -= 3 - i;
      if (i > 4) sensor_error += i - 4;
      IRSensorValues[i] = 1;
    }

    sensors_average += IRSensorValues[i] * i * 100;
    sensors_sum += int(IRSensorValues[i]);

    bitWrite(sensorByte, 7 - i, IRSensorValues[i]);
  }

  delay(30);
  // Serial.println();

  // if (printCounter % 10 == 0) {
  //   printOLED("S - " + String(state) + " | " + String(sensorByte));
  //   printCounter = 0;
  //   printCounter += 1;
  // }

  Serial.println(sensorByte);
}

void IRSensorsPrint() {
  for (int i = 0; i < 8; i++) {
    Serial.print(IRSensorValues[i]);
    Serial.print(" ");
  }

  Serial.print("  sensorByte =  ");
  Serial.print(sensorByte);
  Serial.print("  sensorError =  ");
  Serial.println(sensor_error);
}

int getIRSensorRead(int i){
  switch(i){
    case 0:
      return !digitalRead(pinRightBackIR);
    break;
    case 1:
      return !digitalRead(pinLeftBackIR);
    break;
    case 2:
      return !digitalRead(pinRightFrontIR);
    break;
    case 3:
      return !digitalRead(pinLeftFrontIR);
    break;
  }
}

int getIRBackSensorRead(){
  return getIRSensorRead(1) * 2 + getIRSensorRead(0);
}

int getIRFrontSensorRead(){
  return getIRSensorRead(3) * 2 + getIRSensorRead(2);
}