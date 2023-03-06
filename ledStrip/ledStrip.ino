#include <FastLED.h>

#define LED_PIN     2
#define NUM_LEDS    7

CRGB leds[NUM_LEDS];

int16_t health = 100;

void setup() {

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(16);
  for (int i = 0; i < 5; i++) {
    leds[i] = CRGB ( 0, 0, 255);
    FastLED.show();
    delay(500);
  }

}

void lightPattern(int16_t health){
  switch(health){
    case 80:
    case 70:
      leds[4] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 60:
    case 50:
      leds[3] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 40:
    case 30:
      leds[2] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 20:
    case 10:
      leds[1] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 0:
    case -10:
    case -20:
    case -30:
      leds[0] = CRGB ( 0, 0, 0);
      delay(500);
      //death lights
      leds[0] = CRGB ( 255, 0, 0);
      FastLED.show();
      delay(500);
      leds[0] = CRGB ( 0, 0, 0);
      FastLED.show();
      delay(500); 
      leds[0] = CRGB ( 255, 0, 0);
      FastLED.show();
      delay(500);
      leds[0] = CRGB ( 0, 0, 0);
      FastLED.show();
      delay(500);
      leds[0] = CRGB ( 255, 0, 0);
      FastLED.show();
      delay(500);
      leds[0] = CRGB ( 0, 0, 0);
      FastLED.show();
      delay(500);       
      
      //refill health
      for (int i = 0; i < 5; i++) {
        leds[i] = CRGB ( 0, 0, 255);
        FastLED.show();
        delay(500);
      }
      break;      
  }
}

void loop() {
  health -= 10;

  lightPattern(health);
  
  if(health == 0){
    health = 100;
  }
  delay(500);
  /*
  for (int i = 0; i <= 19; i++) {
    leds[i] = CRGB ( 0, 0, 255);
    FastLED.show();
    delay(40);
  }
  for (int i = 19; i >= 0; i--) {
    leds[i] = CRGB ( 255, 0, 0);
    FastLED.show();
    delay(40);
  }
  */
}
