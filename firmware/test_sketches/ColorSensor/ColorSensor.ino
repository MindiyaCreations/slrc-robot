/// @file    Blink.ino
/// @brief   Blink the first LED of an LED strip
/// @example Blink.ino

#include <FastLED.h>

// How many leds in your strip?
#define NUM_LEDS 1

// For led chips like WS2812, which have a data line, ground, and power, you just
// need to define DATA_PIN.  For led chipsets that are SPI based (four wires - data, clock,
// ground, and power), like the LPD8806 define both DATA_PIN and CLOCK_PIN
// Clock pin only needed for SPI based chipsets when not using hardware SPI
#define DATA_PIN 34
#define SENSOR_PIN A5

// Define the array of leds
CRGB leds[NUM_LEDS];

void setup() { 
    FastLED.addLeds<WS2812B, DATA_PIN, RGB>(leds, NUM_LEDS); 
    Serial.begin(9600);
    pinMode(SENSOR_PIN,INPUT);
}

void loop() { 
  leds[0] = CRGB::Red;
  FastLED.show();
  delay(100);
  int r = analogRead(SENSOR_PIN);
  delay(100);

  leds[0] = CRGB::Green;
  FastLED.show();
  delay(100);
  int g = analogRead(SENSOR_PIN);
  delay(100);

  leds[0] = CRGB::Blue;
  FastLED.show();
  delay(100);
  int b = analogRead(SENSOR_PIN);
  delay(100);

  leds[0] = CRGB::Black;
  FastLED.show();
  delay(100);
  int bl = analogRead(SENSOR_PIN);
  delay(100);

  Serial.print(r);
  Serial.print("\t");
  Serial.print(g);
  Serial.print("\t");
  Serial.print(b);
  Serial.print("\t");
  Serial.print(bl);
  Serial.println();
}
