#include <Servo.h>

#define pinGripperServo 11
#define pinArmServo 12
#define pinLeftServo 10
#define pinRightServo 9
#define pinSortingServo 8
#define pinWaterPumpServo 13

Servo gripperServo;
Servo armServo;
Servo leftServo;
Servo rightServo;
Servo sortingServo;
Servo waterPumpServo;

void setupServo() {
  gripperServo.attach(pinGripperServo);
  armServo.attach(pinArmServo);
  leftServo.attach(pinLeftServo);
  rightServo.attach(pinRightServo);
  sortingServo.attach(pinSortingServo);
  waterPumpServo.attach(pinWaterPumpServo);

  gripperServo.write(5);
  armServo.write(0);
  leftServo.write(75);
  rightServo.write(0);
  sortingServo.write(90);
  waterPumpServo.write(90);
}

void waterPumpServoFunc(){
  waterPumpServo.write(0);
}

void sortingServoFunc(int grab) {
  if (grab == 0) {
    for (int pos = 90; pos <= 180; pos += 1) {
      sortingServo.write(pos);
      delay(2);
    }
  } else if (grab == 1) {
    for (int pos = 180; pos >= 90; pos -= 1) {
      sortingServo.write(pos);
      delay(2);
    }
  } else if (grab == 2) {
    for (int pos = 90; pos >= 0; pos -= 1) {
      sortingServo.write(pos);
      delay(2);
    }
  } else if (grab == 3) {
    for (int pos = 0; pos <= 90; pos += 1) {
      sortingServo.write(pos);
      delay(2);
    }
  }
}

void gripperServoFunc(int grab) {
  // 45 - closed box
  // 43 - closed
  // 5 - open

  // 0 - open -> closed
  // 1 - closed -> open
  // 2 - opened -> closed box
  // 3 - closed box -> open
  if (grab == 0) {
    for (int pos = 5; pos <= 43; pos += 1) {
      gripperServo.write(pos);
      delay(10);
    }
  } else if (grab == 1) {
    for (int pos = 43; pos >= 5; pos -= 1) {
      gripperServo.write(pos);
      delay(10);
    }
  } else if (grab == 2) {
    for (int pos = 5; pos <= 45; pos += 1) {
      gripperServo.write(pos);
      delay(10);
    }
  } else if (grab == 3) {
    for (int pos = 45; pos >= 5; pos -= 1) {
      gripperServo.write(pos);
      delay(10);
    }
  }
}

void leftServoFunc(bool grab) {
  int close = 0;
  int open = 75;
  if (grab) {
    for (int pos = close; pos <= open; pos += 1) {
      leftServo.write(pos);
      delay(10);
    }
  } else {
    for (int pos = open; pos >= close; pos -= 1) {
      leftServo.write(pos);
      delay(10);
    }
  }
}

void rightServoFunc(bool grab) {
  int close = 75;
  int open = 0;
  if (grab) {
    for (int pos = close; pos >= open; pos -= 1) {
      rightServo.write(pos);
      delay(10);
    }
  } else {
    for (int pos = open; pos <= close; pos += 1) {
      rightServo.write(pos);
      delay(10);
    }
  }
}

void armServoFunc(int grab) {
  // 0 - mid
  // 20 - ball drop
  // 120 - box color
  // 95 - ball color
  // 133 - down
  // 130 - down box
  // 60 - wall follower start
  // 110 - ramp
  // 80 - water pump

  // 0 - mid -> ball drop
  // 1 - ball drop -> mid
  // 2 - mid -> box color
  // 3 - mid -> ball color
  // 4 - box color -> down box
  // 5 - ball color -> down
  // 6 - down -> mid
  // 7 - box color -> mid
  // 8 - down box -> mid
  // 9 - wall follower start
  // 10 - ramp
  // 11 - mid
  // 12 - water pump
  if (grab == 0) {
    for (int pos = 0; pos <= 20; pos += 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 1) {
    for (int pos = 20; pos >= 0; pos -= 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 2) {
    for (int pos = 0; pos <= 120; pos += 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 3) {
    for (int pos = 0; pos <= 95; pos += 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 4) {
    for (int pos = 120; pos <= 130; pos += 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 5) {
    for (int pos = 95; pos <= 134; pos += 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 6) {
    for (int pos = 134; pos >= 0; pos -= 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 7) {
    for (int pos = 120; pos >= 0; pos -= 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 8) {
    for (int pos = 130; pos >= 0; pos -= 1) {
      armServo.write(pos);
      delay(10);
    }
  } else if (grab == 9) {
    armServo.write(60);
  } else if (grab == 10) {
    armServo.write(110);
  } else if (grab == 11) {
    armServo.write(0);
  } else if (grab == 12) {
    armServo.write(80);
  }
}