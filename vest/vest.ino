//#define MARK_EXCESS_MICROS  -10
#include <IRremote.hpp> // >v3.0.0
#include <Wire.h>
//#include <Adafruit_GFX.h>
//#include <Adafruit_SSD1306.h>

//#define SCREEN_WIDTH 128 // OLED display width, in pixels
//#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
//Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#include <FastLED.h>

#define LED_PIN     2
#define NUM_LEDS    7
CRGB leds[NUM_LEDS];

#define IR  5
#define BUZZER   A3
int LED_BAR[] = {3, 4};
uint16_t player1Address = 0x0102;
uint16_t player2Address = 0x0103;

uint32_t prevShotTIme;
bool isShot = false;
uint8_t command;
uint8_t gotShot = 0;

int16_t health = 100;

bool isHealthUpdated = false;

void setup()  
{  
  Serial.begin(9600); //initialize serial connection to print on the Serial Monitor of the Arduino IDE
  pinMode(BUZZER,OUTPUT);
  pinMode(LED_BAR[0],OUTPUT);
  pinMode(LED_BAR[1],OUTPUT);
  //pinMode(LED_BAR[2],OUTPUT);
  IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(16);
  for (int i = 0; i < 5; i++) {
    leds[i] = CRGB ( 0, 0, 255);
    FastLED.show();
    delay(40);
  }
  /*
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  delay(2000);
  display.clearDisplay();

  display.setTextSize(5);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  // Display static text
  display.println(100);
  display.display(); 
  */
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

void playLEDBuzzer(){
    digitalWrite(LED_BAR[0],HIGH);
    digitalWrite(LED_BAR[1],HIGH);
    //digitalWrite(BUZZER,HIGH);
    tone(BUZZER, 440, 100);
    delay(200);
    digitalWrite(LED_BAR[0],LOW);
    digitalWrite(LED_BAR[1],LOW);
    //digitalWrite(BUZZER,LOW);    
}
                               
void loop()  
{  
  isHealthUpdated = false;
  if (IrReceiver.decode()) {

    Serial.println("Received something...");    
    IrReceiver.printIRResultShort(&Serial);
    //IrReceiver.printIRResultRawFormatted(&Serial, true); // Prints a summary of the received data
    Serial.println();
    //IrReceiver.resume(); // Important, enables to receive the next IR signal

    if (IrReceiver.decodedIRData.address == player1Address) {
      // set isSHot to true to trigger vibration routine
      isShot = true;
      command = IrReceiver.decodedIRData.command;
      //has_ack = false; 
      gotShot++;  
      Serial.println(F("number of registered shots:"));
      Serial.println(gotShot);
      Serial.println(F("number of gunshots:"));
      Serial.println(command);
    }  
    if(isShot){
      //playLED
      playLEDBuzzer();
      //update health
      health -= 10;
      //update healthbar
      isHealthUpdated = true;
      if(isHealthUpdated){
        lightPattern(health);
      }
      isHealthUpdated = false;
      /*
      display.clearDisplay();
      health -= 10;
      display.setTextSize(5);
      display.setTextColor(WHITE);
      display.setCursor(0, 10);
      // Display static text
      display.println(health);
      display.display();
      //if(health < 0){
      //  health = 0;
      //}
      //display health. show skull if dead
      if(health = 0){
        //show resetting health
        health = 100;
        display.clearDisplay();
        display.setTextSize(4);
        display.setTextColor(WHITE);
        display.setCursor(0, 10);
        // Display static text
        display.println("DEAD");
        display.display(); 
      }
      */      
      isShot = false;
    }
    
    //IrReceiver.resume();
    //delay(200);
    IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
  }  
}  
