//0.1225 steps per cm
//0.1225*400(steps) = 49(cm)
#define CHalfBoxEncoder 210
#define CFullBoxEncoder 250

#define CTask3DistConstant 40
#define initSpeed 20

byte sensorByte;
int sensor_error;

int state = 0;
int movedBoxes = 0;
int prevState = -1;
int completedRows = 0;
int firstUnloadingBayColor = 0;
long task2Steps = 0;
int task2Lane = 0;
int task3Number = 0;
int task3Lines = 0;
int task3Binary[4];
int task3MovedDistanceinBarcode = 0;
int task3RightBoxColor = 0;
int task4GotBox = 0;
int waterPit = 2;

int speedTimer = initSpeed;

void getBoxez() {
  long movedSteps = 0;
  long movedSteps2 = 0;
  long angle = 0;

  moveBackward(50);
  movedSteps -= 50;

  speedTimer = initSpeed;
  while (getProximity() < 255) {
    goStraight();
    movedSteps += 1;
  }
  moveForward(30);
  movedSteps += 30;
  motorControl(5);
  armServoFunc(2);
  int boxColor = getColorSensor(0);
  printOLED("State " + String(state) + " | " + String(task3Number) + " | " + String(boxColor) + " | " + String(task3Number % 2 == 1) + " K");
  if ((boxColor == 1 && task3Number % 2 == 1) || (boxColor == 0 && task3Number % 2 == 0)) {
    armServoFunc(7);
    speedTimer = initSpeed;
    motorControl(2);
    while (getProximity() > 120) {
      goBackward();
      movedSteps -= 1;
      delay(5);
    }
    int maxAngle = 0;

    // delay(600);
    // motorControl(2);

    // moveRightSlow(30);
    // angle += 28;
    // int maxDis = getProximity();
    // int maxAngle = 30;

    // for (int i = 0; i <= 60; i += 2) {
    //   moveLeftSlow(2);
    //   int dis = getProximity();
    //   if (dis > maxDis) {
    //     maxDis = dis;
    //     maxAngle = 30 - i;
    //   }
    //   delay(10);
    // }

    // moveRightSlow(30 + maxAngle);
    // motorControl(5);

    armServoFunc(2);
    armServoFunc(4);

    motorControl(2);
    speedTimer = initSpeed;
    while (getProximity() < 255) {
      goStraight();
      movedSteps2 += 1;
      delay(5);
    }

    for (int i = 0; i < 10; i++) {
      movedSteps2 += 1;
      goStraight();
      delay(5);
    }
    motorControl(5);

    gripperServoFunc(2);
    armServoFunc(8);
    task4GotBox = 1;
    motorControl(2);

    while (movedSteps2 > 0) {
      goBackward();
      movedSteps2 -= 1;
      delay(5);
    }
    while (movedSteps2 < 0) {
      goStraight();
      movedSteps2 += 1;
      delay(5);
    }
    // motorControl(5);
    delay(600);
    motorControl(2);
    if (maxAngle > 0) {
      moveLeftSlow(maxAngle);
      maxAngle = 0;
    }
    if (maxAngle < 0) {
      moveRightSlow(-maxAngle);
      maxAngle = 0;
    }
    // motorControl(5);
    // delay(1000);
    // motorControl(2);
  } else {
    armServoFunc(7);
  }
  motorControl(2);
  while (movedSteps > 0) {
    goBackward();
    movedSteps -= 1;
    delay(10);
  }
  while (movedSteps < 0) {
    goStraight();
    movedSteps += 1;
    delay(10);
  }
}

void getBallz() {
  armServoFunc(3);
  motorControl(2);

  speedTimer = initSpeed;
  for (int i = 0; i < 65; i++) {
    goStraight();
    delay(4);
  }
  Serial.println("Color Read");

  motorControl(5);
  int ballColor = getColorSensorBall(0);
  motorControl(2);

  int steps = 0;

  speedTimer = 3;
  while (getIRFrontSensorRead() != B11) {
    goBackward();
    delay(5);
    steps += 1;
  }
  delay(100);
  alignLine(2);
  armServoFunc(5);

  moveForward(steps);
  gripperServoFunc(0);
  motorControl(5);

  if (ballColor) {
    sortingServoFunc(0);
  } else {
    sortingServoFunc(2);
  }
  armServoFunc(6);
  gripperServoFunc(1);
  delay(200);
  armServoFunc(0);
  delay(500);
  armServoFunc(1);
  if (ballColor) {
    sortingServoFunc(1);
  } else {
    sortingServoFunc(3);
  }
}

void goStraight() {
  moveForward(-1);
  motorPulse(2);
  delay(speedTimer);
  speedTimer = max(speedTimer - 1, 3);
}

void goBackward() {
  moveBackward(-1);
  motorPulse(2);
  delay(speedTimer);
  speedTimer = max(speedTimer - 1, 3);
}

void fullTask() {
  Serial.print("state ");
  Serial.println(state);

  if (prevState != state) {
    if (state < 9) printOLED("State " + String(state));
    else printOLED("State " + String(state) + " | " + String(task3Number) + " | " + String(task3RightBoxColor) + " | " + String(task3Number % 2 == 1));
    prevState = state;

    setBuzzer(1);
    delay(50);
    setBuzzer(0);
  }

  ///////////////////////////////////// TASK 1 ///////////////////////////////////

  if (state == 0) {
    Serial.println("Move until white line");
    state = 1;
    if (completedRows == 5) state = 6;
  } else if (state == 1) {
    motorControl(2);
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);
    state = 2;
  } else if (state == 2) {
    moveForward(CHalfBoxEncoder);
    turn90(0);
    state = 3;

  } else if (state == 3) {
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    movedBoxes += 1;
    alignLine(0);

    if (getColor() == 1) {
      Serial.println("Get Ballz");
      state = 4;
    } else {
      Serial.println("White line");
      state = 3;
    }
  } else if (state == 4) {
    motorControl(5);
    getBallz();
    motorControl(2);
    state = 5;
  } else if (state == 5) {

    int initBoxes = movedBoxes;

    while (movedBoxes > 0) {
      speedTimer = initSpeed;
      while (getIRFrontSensorRead() == B00) {
        goBackward();
      }
      alignLine(2);
      movedBoxes -= 1;
    }

    if (completedRows == 4) {
      while (getIRBackSensorRead() == B00) {
        goBackward();
      }
      alignLine(6);
      delay(100);
      moveForward(10);
    }

    turn90(1);

    state = 0;

    completedRows++;

  } else if (state == 6) {
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);
    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goStraight();
    }
    alignLine(1);
    moveForward(40);
    turn90(0);
    while (getProximity() > 245) {
      goBackward();
    }
    // motorControl(5);
    delay(500);
    motorControl(2);
    state = 7;
  }

  ///////////////////////////////////// TASK 2 ///////////////////////////////////


  else if (state == 7) {
    int laneEdge = 290;
    speedTimer = initSpeed;
    while (getProximity() < 250) {
      goStraight();
      task2Steps += 1;

      if (task2Steps > 720) {  // 105cm
        armServoFunc(9);
        if (task2Lane == 0) {
          turn90(1);
          moveForward(laneEdge / 2);
          turn90(0);
        }
        if (task2Lane == 1) {
          turn90(0);
          moveForward(laneEdge / 2);
          turn90(1);
        }
        armServoFunc(10);
        for (int i = 0; i < 550; i++) {
          moveForwardSlower();
        }
        armServoFunc(9);
        while (getProximity() < 80) {
          moveForwardSlower();
        }
        armServoFunc(11);
        while (getProximity() < 255) {
          moveForwardSlower();
        }
        state = 8;
      }
    }
    if (state != 8) {
      moveForward(35);
      task2Steps += 35;
      if (task2Lane == 0) {
        turn90(1);
        moveForward(laneEdge);
        turn90(0);
        if (getProximity() > 250) {
          state = 8;
        } else {
          task2Lane = 1;
        }
      } else if (task2Lane == 1) {
        turn90(0);
        moveForward(laneEdge);
        turn90(1);
        if (getProximity() > 250) {
          state = 8;
        } else {
          task2Lane = 0;
        }
      }
    }
  }

  ///////////////////////////////////// TASK 3 ///////////////////////////////////

  else if (state == 8) {
    turn90(0);
    speedTimer = initSpeed;
    while (getProximity() < 255) {
      goStraight();
    }
    delay(50);
    moveBackward(60);
    turn90(0);
    moveBackward(20);

    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);

    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(4);
    moveForward(60);

    delay(100);

    // motorControl(5);
    task3RightBoxColor = 0;
    // task3RightBoxColor = getColorUnloadBox();
    // if (task3RightBoxColor == 1) setColor(0, 0, 0, 255);
    // else setColor(0, 255, 0, 0);
    // delay(1000);
    // setColor(0, 0, 0, 0);
    // motorControl(2);

    moveBackward(40);
    turn90(1);
    speedTimer = initSpeed;
    state = 9;
    task3MovedDistanceinBarcode = 0;
  } else if (state == 9) {
    while (getIRFrontSensorRead() % 2 == 0) {
      goStraight();
      task3MovedDistanceinBarcode += 1;
    }
    long val = 0;
    while (getIRFrontSensorRead() % 2 == 1) {
      goStraight();
      task3MovedDistanceinBarcode += 1;
      val++;
    }
    task3Binary[task3Lines] = val;
    task3Lines += 1;

    if (task3Lines == 4) {
      task3Number = 0;
      String printToOLED = "";
      for (int i = 0; i < 4; i++) {
        printToOLED += String(task3Binary[i]) + " | ";
      }
      for (int i = 0; i < 4; i++) {
        task3Number += (task3Binary[i] > CTask3DistConstant) * int(1 << i);
      }
      printToOLED += " | " + String(task3Number);
      printOLED(printToOLED);
      motorControl(5);
      delay(1000);
      motorControl(2);
      state = 10;
    }
  } else if (state == 10) {
    turn180();
    speedTimer = initSpeed;
    moveForward(task3MovedDistanceinBarcode);
    speedTimer = initSpeed;
    while (getProximity() < 250) {
      goStraight();
    }
    moveForward(20);
    turn90(0);
    speedTimer = initSpeed;
    while (getIRBackSensorRead() != B00) {
      goStraight();
    }
    moveForward(40);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goBackward();
    }
    alignLine(6);
    moveBackward(60);

    motorControl(5);
    if (task3RightBoxColor && (task3Number % 2 == 1)) rightServoFunc(0);
    else leftServoFunc(0);
    delay(3000);
    motorControl(2);

    moveForward(80);
    turn90(1);

    moveBackward(2 * CFullBoxEncoder);
    speedTimer = initSpeed;
    while (getIRBackSensorRead() != B11) {
      goBackward();
    }
    alignLine(6);

    moveForward(70);
    turn90(0);
    moveForward(80);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goBackward();
    }
    alignLine(6);

    moveBackward(60);

    motorControl(5);
    if (task3RightBoxColor && (task3Number % 2 == 1)) leftServoFunc(0);
    else rightServoFunc(0);
    delay(3000);
    motorControl(2);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B11) {
      goStraight();
    }
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(4);

    moveBackward(30);
    turn90(1);
    moveForward(30);
    delay(200);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goBackward();
    }
    delay(300);
    alignLine(6);
    turn90(0);
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() != B11) {
      goStraight();
    }
    alignLine(8);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() != B11) {
      goStraight();
    }
    alignLine(1);
    moveForward(10);

    turn90(0);
    state = 11;
  }

  ///////////////////////////////////// TASK 4 ///////////////////////////////////

  else if (state == 11) {
    moveForward(305);
    turn90(0);
    moveBackward(30);
    delay(300);
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);
    moveForward(80);

    int isTurn45 = 0;

    for (int i = 0; i < 3; i++) {
      if (task4GotBox == 0) {
        turn45(0);
        // motorControl(5);
        delay(100);
        motorControl(2);
        if (getProximity() > 120) {
          getBoxez();
        }
        turn90(1);
        // motorControl(5);
        delay(100);
        motorControl(2);
        if (task4GotBox == 0 && getProximity() > 120) {
          getBoxez();
        }
        if (i != 2) {
          turn45(0);
        } else {
          isTurn45 = 1;
        }
      }
      if (i == 0) {
        moveForward(90);
        // motorControl(5);
        delay(100);
        motorControl(2);
        while (getIRBackSensorRead() == B00) {
          goBackward();
        }
        alignLine(6);
        // motorControl(5);
        delay(100);
        motorControl(2);
        moveForward(190);
      } else if (i == 1) {
        speedTimer = initSpeed;
        while (getIRFrontSensorRead() == B00) {
          goStraight();
        }
        alignLine(4);
        // motorControl(5);
        delay(100);
        motorControl(2);
        alignLine(7);
        moveBackward(130);
      } else if (i == 2) {
        // motorControl(5);
        delay(100);
        motorControl(2);
        // moveBackward(20);
        //   speedTimer = initSpeed;
        //   while (getIRFrontSensorRead() == B00) {
        //     goStraight();
        //   }
        //   alignLine(4);
        //   alignLine(7);
        //   moveBackward(130);
      }
    }

    if (isTurn45) turn45(1);
    else turn90(1);
    moveForward(242);
    turn90(0);

    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(4);
    // motorControl(5);
    delay(100);
    motorControl(2);
    alignLine(7);
    moveBackward(120);

    for (int i = 0; i < 3; i++) {
      if (task4GotBox == 0) {
        turn45(1);
        // motorControl(5);
        delay(100);
        motorControl(2);
        if (getProximity() > 120) {
          getBoxez();
        }
        turn45(0);
      }
      if (i == 0) {
        speedTimer = initSpeed;
        while (getIRFrontSensorRead() == B00) {
          goStraight();
        }
        // motorControl(5);
        delay(100);
        motorControl(2);
        alignLine(7);
        moveBackward(370);
      } else if (i == 1) {
        speedTimer = initSpeed;
        while (getIRFrontSensorRead() == B00) {
          goBackward();
        }
        // motorControl(5);
        delay(100);
        motorControl(2);
        alignLine(8);
        moveForward(70);
      }
    }

    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goBackward();
    }
    alignLine(2);
    turn180();

    // speedTimer = initSpeed;
    // while (getIRBackSensorRead() == B00) {
    //   goStraight();
    // }
    // alignLine(1);

    state = 12;
  }

  ///////////////////////////////////// TASK 5 ///////////////////////////////////

  else if (state == 12) {
    speedTimer = initSpeed;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goStraight();
    }
    alignLine(1);

    speedTimer = initSpeed;
    while (getProximity() < 255) {
      goStraight();
    }

    turn90(1);

    speedTimer = initSpeed;
    while (getSonarDistance(0) < 20) {
      goStraight();
    }

    moveForward(160);
    turn90(0);

    moveForward(320);

    if (task3Number % 2 == 1) {
      turn90(0);
      speedTimer = initSpeed;
      while (getIRFrontSensorRead() == B00) {
        goStraight();
      }
      alignLine(0);

      moveForward(60);

      armServoFunc(2);
      armServoFunc(4);
      gripperServoFunc(3);
      armServoFunc(8);

      speedTimer = initSpeed;
      while (getIRFrontSensorRead() == B00) {
        goBackward();
      }
      alignLine(2);
      // moveBackward(90);
      turn90(1);
    }

    speedTimer = initSpeed;
    while (getProximity() < 255) {
      goStraight();
    }
    moveForward(60);

    turn90(1);

    speedTimer = initSpeed;
    while (getSonarDistance(0) < 20) {
      goStraight();
    }

    moveForward(160);

    if (task3Number % 2 == 0) {
      turn90(0);
      speedTimer = initSpeed;
      while (getIRFrontSensorRead() == B00) {
        goStraight();
      }
      alignLine(0);

      moveForward(60);

      armServoFunc(2);
      armServoFunc(4);
      gripperServoFunc(3);
      armServoFunc(8);

      speedTimer = initSpeed;
      while (getIRFrontSensorRead() == B00) {
        goBackward();
      }
      alignLine(2);
      // moveBackward(90);
      turn90(1);
    }

    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);

    speedTimer = initSpeed;
    while (getIRBackSensorRead() == B00) {
      goStraight();
    }
    alignLine(1);
    state = 13;

    // task3Number = (task3Number + 1) % 2;
    // motorControl(5);
    // while (getInputVal(0) == 0) {}
    // delay(1000);
    motorControl(2);
  }

  ///////////////////////////////////// TASK 6 ///////////////////////////////////
  else if (state == 13) {
    moveForward(150);
    turn90(1);
    moveForward(250);
    turn90(0);
    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);

    moveForward(80);

    turn90(1);

    long stepCounter = 0;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
      stepCounter += 1;
    }

    motorControl(5);
    armServoFunc(12);
    int ballColor = getColorSensorBall(0);
    armServoFunc(11);
    delay(1000);
    motorControl(2);
    moveBackward(stepCounter);
    turn90(0);

    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }
    alignLine(0);
    moveForward(80);
    turn90(1);

    stepCounter = 0;
    while (getIRFrontSensorRead() == B00) {
      goStraight();
      stepCounter += 1;
    }

    motorControl(5);
    armServoFunc(12);
    ballColor = getColorSensorBall(0);
    armServoFunc(11);
    delay(1000);
    motorControl(2);
    moveBackward(stepCounter);
    turn180();

    while (getIRFrontSensorRead() == B00) {
      goStraight();
    }

    moveForward(35);

    turn90(1);

    motorControl(5);
    delay(1000);

    waterPumpServoFunc();

    delay(1000);
    motorControl(2);

    if (waterPit == 0) {
      moveBackward(250);
    } else if (waterPit == 2) {
      moveForward(245);
    }

    turn90(0);

    while (getIRBackSensorRead() == B00) {
      goBackward();
    }
    alignLine(6);

    moveBackward(30);

    waterPump(1);

    motorControl(5);

    delay(15000);

    waterPump(0);

    for (int i = 0; i < 3; i++) {
      setBuzzer(1);
      delay(1000);
      setBuzzer(0);
      delay(1000);
    }

    state = 100;
  }
}


void setup() {
  Serial.begin(115200);
  Serial.println("Started");

  setupMotor();
  setupStepperMotor();
  setupServo();
  setupColorSensor();
  setupI2C();
  setupIO();
  setupIRSensor();
  setupSonarSensors();

  while (getInputVal(0) == 0) {
    if (getInputVal(1) == 1) {
      waterPit = (waterPit + 1) % 3;
      printOLED("Starting Zeven | " + String(waterPit));
      while (getInputVal(1) == 1)
        ;
    }
    if(getInputVal(2)){
      state = 12;
    }
  }

  delay(1000);


  motorControl(2);
}

void loop() {
  fullTask();
}
