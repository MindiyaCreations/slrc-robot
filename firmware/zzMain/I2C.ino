#include <SparkFun_APDS9960.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Adafruit_TCS34725.h"
#include "GY521.h"

GY521 gyro(0x68);
Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32);
SparkFun_APDS9960 TOF = SparkFun_APDS9960();
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

void setupI2C() {
  Wire.begin();

  if (TOF.init()) {
    Serial.println(F("APDS-9960 initialization complete"));
  } else {
    Serial.println(F("Something went wrong during APDS-9960 init!"));
  }
  if (!TOF.setProximityGain(PGAIN_2X)) {
    Serial.println(F("Something went wrong trying to set PGAIN"));
  }
  if (TOF.enableProximitySensor(false)) {
    Serial.println(F("Proximity sensor is now running"));
  } else {
    Serial.println(F("Something went wrong during sensor init!"));
  }

  display.begin();
  display.display();
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Starting Zeven");
  display.setCursor(0, 0);
  display.display();

  tcs.begin();
}

void printOLED(String txt) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(txt);
  display.setCursor(0, 0);
  display.display();
}

int getProximity() {
  uint8_t dis;
  TOF.readProximity(dis);
  // Serial.print("TOF: ");
  // Serial.println(dis);
  return int(dis);
}

float getAngle() {
  return 0;
}

int getErrorAngle(float a, float b) {
  if (a < b) {
    float c = a;
    a = b;
    b = c;
  }
  int val = abs(min(a - b, (360 - a) + b));
  if (a - b < (360 - a) + b) return -val;
  return val;
}

int getColor() {
  float r, g, b;
  tcs.setInterrupt(false);
  delay(60);
  tcs.getRGB(&r, &g, &b);
  tcs.setInterrupt(true);

  Serial.print("Red: ");
  Serial.print(r);
  Serial.print("  Green: ");
  Serial.print(g);
  Serial.print(". Blue: ");
  Serial.print(b);
  Serial.println();

  if (g > 115) return 1;
  return 0;

  // if(r>g && r>b)return 0;
  // if(g>r && g>b)return 1;
  // return 2;
}

int getColorUnloadBox() {
  float rSum = 0, gSum = 0, bSum = 0;

  for (int i = 0; i < 20; i++) {
    float r, g, b;
    tcs.setInterrupt(false);
    delay(60);
    tcs.getRGB(&r, &g, &b);
    tcs.setInterrupt(true);
    rSum += r;
    gSum += g;
    bSum += b;
  }

  Serial.print("Red: ");
  Serial.print(rSum);
  Serial.print("  Green: ");
  Serial.print(gSum);
  Serial.print(". Blue: ");
  Serial.print(bSum);
  Serial.println();

  if (bSum > 2300) return 1;
  return 0;
}