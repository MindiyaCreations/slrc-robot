#include <Servo.h>

#define PinServo1 8
#define PinServo2 9
#define PinServo3 10
#define PinServo4 11

#define L1 4
#define L2 5
#define R1 6
#define R2 7

#define stepPin 44
#define dirPin 46

int a = 0, b = 0, c = 0, d = 0;

Servo Servo1;
Servo Servo2;
Servo Servo3;
Servo Servo4;

void run(int l1, int l2, int r1, int r2) {
  analogWrite(L1, l1);
  analogWrite(L2, l2);
  analogWrite(R1, r1);
  analogWrite(R2, r2);
}

void print_counter() {
  Serial.print(a);
  Serial.print("\t");
  Serial.print(b);
  Serial.print("\t");
  Serial.print(c);
  Serial.print("\t");
  Serial.print(d);
  Serial.println();

  a = 0;
  b = 0;
  c = 0;
  d = 0;
}

void cnta() {
  a++;
}
void cntb() {
  b++;
}
void cntc() {
  c++;
}
void cntd() {
  d++;
}

int val = 0;

void setup() {
  Serial.begin(9600);
  pinMode(L1, OUTPUT);
  pinMode(L2, OUTPUT);
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);

  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);

  Servo1.attach(PinServo1);
  Servo2.attach(PinServo2);
  Servo3.attach(PinServo3);
  Servo4.attach(PinServo4);


  // attachInterrupt(digitalPinToInterrupt(2), cnta, RISING);
  // attachInterrupt(digitalPinToInterrupt(3), cntb, RISING);
  // attachInterrupt(digitalPinToInterrupt(18), cntc, RISING);
  // attachInterrupt(digitalPinToInterrupt(19), cntd, RISING);

  run(0, 0, 0, 0);

  Serial.println("Started");
}

void loop() {

  if (Serial.available()) {
    val = Serial.parseInt();

    attachInterrupt(digitalPinToInterrupt(2), cnta, RISING);
    attachInterrupt(digitalPinToInterrupt(3), cntb, RISING);
    attachInterrupt(digitalPinToInterrupt(18), cntc, RISING);
    attachInterrupt(digitalPinToInterrupt(19), cntd, RISING);

    run(200, 0, 200, 0);
    delay(val);
    run(0, 0, 0, 0);
    print_counter();
    detachInterrupt(digitalPinToInterrupt(2));
    detachInterrupt(digitalPinToInterrupt(3));
    detachInterrupt(digitalPinToInterrupt(18));
    detachInterrupt(digitalPinToInterrupt(19));
  }

  // for (int pos = 0; pos <= 180; pos += 1) {
  //   Servo1.write(pos);
  //   Servo2.write(pos);
  //   Servo3.write(pos);
  //   Servo4.write(pos);
  //   delay(15);
  // }
  // for (intpos = 180; pos >= 0; pos -= 1) {
  //   Servo1.write(pos);
  //   Servo2.write(pos);
  //   Servo3.write(pos);
  //   Servo4.write(pos);
  //   delay(15);
  // }

  // digitalWrite(dirPin,HIGH); // Enables the motor to move in a particular direction
  // // Makes 200 pulses for making one full cycle rotation
  // for(int x = 0; x < 800; x++) {
  //   digitalWrite(stepPin,HIGH);
  //   delayMicroseconds(700);    // by changing this time delay between the steps we can change the rotation speed
  //   digitalWrite(stepPin,LOW);
  //   delayMicroseconds(700);
  // }
  // delay(1000); // One second delay

  // digitalWrite(dirPin,LOW); //Changes the rotations direction
  // // Makes 400 pulses for making two full cycle rotation
  // for(int x = 0; x < 1600; x++) {
  //   digitalWrite(stepPin,HIGH);
  //   delayMicroseconds(500);
  //   digitalWrite(stepPin,LOW);
  //   delayMicroseconds(500);
  // }
  // delay(1000);

  // print_counter();
  // run(250,0,250,0);
  // delay(2000);
  // print_counter();
  // run(100,0,100,0);
  // delay(2000);
  // print_counter();
  // run(0,0,0,0);
  // delay(2000);
  // print_counter();
  // run(0,100,0,100);
  // delay(2000);
  // print_counter();
  // run(0,250,0,250);
  // delay(2000);
  // print_counter();
  // run(0,100,0,100);
  // delay(2000);
  // print_counter();
  // run(0,0,0,0);
  // delay(2000);
  // print_counter();
}
