#include "TCA9548.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SparkFun_APDS9960.h>

PCA9546 MP(0x70);

Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32);

SparkFun_APDS9960 TOF1 = SparkFun_APDS9960();

void setup() {
  Serial.begin(115200);

  Wire.begin();
  if (MP.begin() == false)
  {
    Serial.println("Multiplexer error");
  }
  int channels = MP.channelCount();

  Serial.print("Multiplexre Channels: ");
  Serial.println(channels);

  MP.selectChannel(3);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.display();
  delay(1000);
  display.clearDisplay();
  display.display();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("Connecting to SSID\n'adafruit':");
  display.setCursor(0,0);
  display.display(); // actually display all of the above

  MP.selectChannel(0);
  if ( TOF1.init() ) {
    Serial.println(F("APDS-9960 initialization complete"));
  } else {
    Serial.println(F("Something went wrong during APDS-9960 init!"));
  }
}

void loop() {
  MP.selectChannel(0);
  uint8_t dis;
  if ( !TOF1.readProximity(dis) ) {
    Serial.println("Error reading proximity value");
  } else {
    Serial.print("Proximity: ");
    Serial.println(dis);
  }
  delay(100);

  // MP.selectChannel(3);
  // display.clearDisplay();
  // display.display();
  // display.setTextSize(1);
  // display.setTextColor(SSD1306_WHITE);
  // display.setCursor(0,0);
  // display.print(millis());
  // display.setCursor(0,0);
  // display.display(); // actually display all of the above
  // delay(100);
}
