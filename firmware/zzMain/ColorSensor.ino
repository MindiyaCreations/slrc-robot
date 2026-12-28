#include <FastLED.h>

#define pinC1Sensor A1
#define pinC1LED 32
#define pinC2Sensor A3
#define pinC2LED 41
#define pinC3Sensor A5
#define pinC3LED 34

#define pinTiltSensor 33

CRGB ColorSensor[3][1];

void setupColorSensor() {
  pinMode(pinC1Sensor, INPUT);
  pinMode(pinC2Sensor, INPUT);
  pinMode(pinC3Sensor, INPUT);

  pinMode(pinTiltSensor, INPUT);

  FastLED.addLeds<WS2812B, pinC1LED, RGB>(ColorSensor[0], 1);
  FastLED.addLeds<WS2812B, pinC2LED, RGB>(ColorSensor[1], 1);
  FastLED.addLeds<WS2812B, pinC3LED, RGB>(ColorSensor[2], 1);
}

int getTiltSensor(){
  return digitalRead(pinTiltSensor);
} 

void setColor(int id, int r, int g, int b) {
  ColorSensor[id][0] = CRGB(g, r, b);
  FastLED.show();
}

int getColorSensor(int sensor) {
  int pinCSensor = pinC1Sensor;
  if (sensor == 1) pinCSensor = pinC2Sensor;
  else if (sensor == 2) pinCSensor = pinC3Sensor;

  setColor(sensor, 255, 0, 0);
  float r = analogRead(pinCSensor);
  for (int i = 0; i < 19; i++) {
    r += analogRead(pinCSensor);
    delay(50);
  }
  r /= 20;

  // setColor(sensor, 0, 255, 0);
  // int g = analogRead(pinCSensor);
  // for (int i = 0; i < 19; i++) {
  //   g += analogRead(pinCSensor);
  //   delay(50);
  // }
  // g /= 20;

  setColor(sensor, 0, 0, 255);
  int b = analogRead(pinCSensor);
  for (int i = 0; i < 19; i++) {
    b += analogRead(pinCSensor);
    delay(50);
  }
  b /= 20;

  setColor(sensor, 0, 0, 0);
  delay(10);

  Serial.print(r);
  Serial.print("\t");
  Serial.print(b);
  Serial.println();

  if (r > b) return 0;
  return 1;
}

int getColorSensorBall(int sensor) {
  // 1 - Yellow
  // 0 - White
  int pinCSensor = pinC1Sensor;
  if (sensor == 1) pinCSensor = pinC2Sensor;
  else if (sensor == 2) pinCSensor = pinC3Sensor;

  setColor(sensor, 165, 0, 0);
  long r = 0;
  for (int i = 0; i < 20; i++) {
    r += analogRead(pinCSensor);
    delay(50);
  }

  setColor(sensor, 0, 0, 255);
  long b = 0;
  for (int i = 0; i < 20; i++) {
    b += analogRead(pinCSensor);
    delay(50);
  }
  setColor(sensor, 0, 0, 0);

  Serial.print(r);
  Serial.print(" ");
  Serial.println(b);

  return b > r;
}
