#define pinRStep 6
#define pinRDir 18
#define pinLStep 19
#define pinLDir 7
#define pinLEnable 25
#define pinREnable 26

#define CmaxSpeedDelay 10
#define CminSpeedDelay 3
#define CminAccelDist 40


void setupMotor() {
  pinMode(pinLStep, OUTPUT);
  pinMode(pinLDir, OUTPUT);
  pinMode(pinRStep, OUTPUT);
  pinMode(pinRDir, OUTPUT);
  pinMode(pinLEnable, OUTPUT);
  pinMode(pinREnable, OUTPUT);
  motorControl(5);
}

void motorControl(int mode) {
  if (mode == 0 or mode == 2) { digitalWrite(pinLEnable, LOW); }
  if (mode == 1 or mode == 2) { digitalWrite(pinREnable, LOW); }
  if (mode == 3 or mode == 5) { digitalWrite(pinLEnable, HIGH); }
  if (mode == 4 or mode == 5) { digitalWrite(pinREnable, HIGH); }
}

void motorPulse(int mode) {
  if (mode == 0 or mode == 2) { digitalWrite(pinLStep, HIGH); }
  if (mode == 1 or mode == 2) { digitalWrite(pinRStep, HIGH); }
  delayMicroseconds(2000);
  if (mode == 0 or mode == 2) { digitalWrite(pinLStep, LOW); }
  if (mode == 1 or mode == 2) { digitalWrite(pinRStep, LOW); }
  delayMicroseconds(2000);
}

void moveLeft(int dis) {
  digitalWrite(pinLDir, HIGH);
  digitalWrite(pinRDir, HIGH);
  if (dis == -1) return;
  int maxSpeedDelay = CmaxSpeedDelay;
  int minSpeedDelay = CminSpeedDelay;
  int minAccelDist = min(CminAccelDist, dis);

  for (int i = 0; i < minAccelDist / 2; i++) {
    int delayTime = maxSpeedDelay - (maxSpeedDelay - minSpeedDelay) * i / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
  for (int i = 0; i < (dis - minAccelDist); i++) {
    motorPulse(2);
    delay(minSpeedDelay);
  }
  for (int i = minAccelDist / 2; i < minAccelDist; i++) {
    int delayTime = minSpeedDelay + (maxSpeedDelay - minSpeedDelay) * (i - minAccelDist / 2) / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
}

void moveRight(int dis) {
  digitalWrite(pinLDir, LOW);
  digitalWrite(pinRDir, LOW);
  if (dis == -1) return;
  int maxSpeedDelay = CmaxSpeedDelay;
  int minSpeedDelay = CminSpeedDelay;
  int minAccelDist = min(CminAccelDist, dis);

  for (int i = 0; i < minAccelDist / 2; i++) {
    int delayTime = maxSpeedDelay - (maxSpeedDelay - minSpeedDelay) * i / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
  for (int i = 0; i < (dis - minAccelDist); i++) {
    motorPulse(2);
    delay(minSpeedDelay);
  }
  for (int i = minAccelDist / 2; i < minAccelDist; i++) {
    int delayTime = minSpeedDelay + (maxSpeedDelay - minSpeedDelay) * (i - minAccelDist / 2) / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
}

void moveRightSlow(int dis) {
  digitalWrite(pinLDir, LOW);
  digitalWrite(pinRDir, LOW);
  if (dis == -1) return;
  for (int i = 0; i < dis; i++) {
    motorPulse(2);
    delay(10);
  }
}

void moveLeftSlow(int dis) {
  digitalWrite(pinLDir, HIGH);
  digitalWrite(pinRDir, HIGH);
  if (dis == -1) return;
  for (int i = 0; i < dis; i++) {
    motorPulse(2);
    delay(10);
  }
}

void moveForwardSlower() {
  digitalWrite(pinLDir, LOW);
  digitalWrite(pinRDir, HIGH);
  motorPulse(2);
  delay(10);
}

void moveForward(int dis) {
  digitalWrite(pinLDir, LOW);
  digitalWrite(pinRDir, HIGH);
  if (dis == -1) return;
  int maxSpeedDelay = CmaxSpeedDelay;
  int minSpeedDelay = CminSpeedDelay;
  int minAccelDist = min(CminAccelDist, dis);

  for (int i = 0; i < minAccelDist / 2; i++) {
    int delayTime = maxSpeedDelay - (maxSpeedDelay - minSpeedDelay) * i / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
  for (int i = 0; i < (dis - minAccelDist); i++) {
    motorPulse(2);
    delay(minSpeedDelay);
  }
  for (int i = minAccelDist / 2; i < minAccelDist; i++) {
    int delayTime = minSpeedDelay + (maxSpeedDelay - minSpeedDelay) * (i - minAccelDist / 2) / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
}

void moveBackward(int dis) {
  digitalWrite(pinLDir, HIGH);
  digitalWrite(pinRDir, LOW);
  if (dis == -1) return;
  int maxSpeedDelay = CmaxSpeedDelay;
  int minSpeedDelay = CminSpeedDelay;
  int minAccelDist = min(CminAccelDist, dis);

  for (int i = 0; i < minAccelDist / 2; i++) {
    int delayTime = maxSpeedDelay - (maxSpeedDelay - minSpeedDelay) * i / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
  for (int i = 0; i < (dis - minAccelDist); i++) {
    motorPulse(2);
    delay(minSpeedDelay);
  }
  for (int i = minAccelDist / 2; i < minAccelDist; i++) {
    int delayTime = minSpeedDelay + (maxSpeedDelay - minSpeedDelay) * (i - minAccelDist / 2) / (minAccelDist / 2);
    motorPulse(2);
    delay(delayTime);
  }
}

void turn90(int isLeft) {
  if (isLeft) {
    moveLeft(116);
  } else {
    moveRight(116);
  }
}

void turn45(int isLeft) {
  if (isLeft) {
    moveLeft(58);
  } else {
    moveRight(58);
  }
}

void turn180() {
  moveLeft(232);
}

void alignLine(int isFrontSensor) {
  // 0 - Front Sensors Forward
  // 1 - Back Sensors Forward
  // 2 - Front Sensors Backward
  // 3 - Back Sensors Backward
  // 4 - Front Sensors Forward from start of the line
  // 5 - Back Sensors Forward from start of the line
  // 6 - Back Sensors Backward from start of the line
  // 7 - Front Sensors Backward from in the line
  // 8 - Front Sensors Forward from in the line
  // 9 - Front Sensors Backward from start of the line
  if (isFrontSensor == 0) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRFrontSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
    sensorRead = getIRFrontSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRFrontSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  } else if (isFrontSensor == 1) {
    int sensorRead = getIRBackSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRBackSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
    sensorRead = getIRBackSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRBackSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
  } else if (isFrontSensor == 2) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRFrontSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
    sensorRead = getIRFrontSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRFrontSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  } else if (isFrontSensor == 3) {
    int sensorRead = getIRBackSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRBackSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
    sensorRead = getIRBackSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRBackSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
  } else if (isFrontSensor == 4) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRFrontSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
  } else if (isFrontSensor == 5) {
    int sensorRead = getIRBackSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRBackSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  } else if (isFrontSensor == 6) {
    int sensorRead = getIRBackSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRBackSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  } else if (isFrontSensor == 7) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRFrontSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  } else if (isFrontSensor == 8) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B00) {
      sensorRead = getIRFrontSensorRead();
      moveForward(-1);
      delay(10);
      if (sensorRead == B11) motorPulse(2);
      else if (sensorRead == B10) motorPulse(1);
      else if (sensorRead == B01) motorPulse(0);
    }
  }else if (isFrontSensor == 9) {
    int sensorRead = getIRFrontSensorRead();
    while (sensorRead != B11) {
      sensorRead = getIRFrontSensorRead();
      moveBackward(-1);
      delay(10);
      if (sensorRead == B00) motorPulse(2);
      else if (sensorRead == B10) motorPulse(0);
      else if (sensorRead == B01) motorPulse(1);
    }
  } 
}