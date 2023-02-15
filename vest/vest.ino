//#define MARK_EXCESS_MICROS  -10
#include <IRremote.hpp> // >v3.0.0
                                           
#define IR  5
#define BUZZER   A3
int LED_BAR[] = {2, 3, 4};
uint16_t player1Address = 0x0102;
uint16_t player2Address = 0x0103;

uint32_t prevShotTIme;
bool isShot = false;
uint8_t command;
uint8_t gotShot = 0;

void setup()  
{  
  Serial.begin(9600); //initialize serial connection to print on the Serial Monitor of the Arduino IDE
  pinMode(BUZZER,OUTPUT);
  pinMode(LED_BAR[0],OUTPUT);
  pinMode(LED_BAR[1],OUTPUT);
  pinMode(LED_BAR[2],OUTPUT);
  IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
}  
                               
void loop()  
{  
  if (IrReceiver.decode()) {

    Serial.println("Received something...");    
    IrReceiver.printIRResultShort(&Serial);
    //IrReceiver.printIRResultRawFormatted(&Serial, true); // Prints a summary of the received data
    Serial.println();
    //IrReceiver.resume(); // Important, enables to receive the next IR signal

    if (IrReceiver.decodedIRData.address == player2Address) {
      // set isSHot to true to trigger vibration routine
      isShot = true;
      command = IrReceiver.decodedIRData.command;
      //has_ack = false; 
      gotShot++;  
      Serial.println("number of registered shots:");
      Serial.println(gotShot);
      Serial.println("number of gunshots:");
      Serial.println(command);
    }  
    if(isShot){
      //playLED
      digitalWrite(LED_BAR[0],HIGH);
      digitalWrite(LED_BAR[1],HIGH);
      digitalWrite(LED_BAR[2],HIGH);
      //digitalWrite(BUZZER,HIGH);
      tone(BUZZER, 440, 100);
      delay(200);
      digitalWrite(LED_BAR[0],LOW);
      digitalWrite(LED_BAR[1],LOW);
      digitalWrite(LED_BAR[2],LOW);
      //digitalWrite(BUZZER,LOW);       
      isShot = false;
    }
    
    //IrReceiver.resume();
    //delay(200);
    IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
  }  
}  
