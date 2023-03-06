#include "pitches.h"
#include <IRremote.hpp>

#define TRIGGER     4 // actually an input trigger
#define LED         13
#define IR          5
#define BUZZER      3

uint16_t player1Address = 0x0102;
uint16_t player2Address = 0x0103;
uint8_t command = 0;

int buttonState = LOW; //this variable tracks the state of the button, low if not pressed, high if pressed
int ledState = -1; //this variable tracks the state of the LED, negative if off, positive if on

long lastDebounceTime = 0;  // the last time the output pin was toggled
long debounceDelay = 50;

bool isTriggerPulled = false;

// An IRsend instance is used to send data
IRsend sender;

// notes in the melody:
int melody[] = {

  NOTE_C4, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_G3, 0, NOTE_B3, NOTE_C4
};

// note durations: 4 = quarter note, 8 = eighth note, etc.:
int noteDurations[] = {

  4, 8, 8, 4, 4, 4, 4, 4
};

int abc[] = {262, 294, 330, 370, 392, 440, 494, 523};

void setup(){ 
    Serial.begin(115200);
    pinMode(TRIGGER, INPUT);
    pinMode(LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    IrSender.begin(IR);
}

void loop()
{
  //IR got some problem
  //switching transmitter doesnt fix the issue
  //hence issue might be cable or connections to ir 
  //resoldered to pin 5, still not working
  //
  /*
  IrSender.sendNEC(player2Address,command,0);
  //Serial.println(player1Address);
  digitalWrite(LED,HIGH);
  //digitalWrite(BUZZER,HIGH);
  delay(300);
  //digitalWrite(BUZZER,LOW);
  digitalWrite(LED,LOW);
  delay(2000);
  */
  //buzzer works!!!
  /*
  digitalWrite(BUZZER,HIGH);
  delay(100);
  digitalWrite(BUZZER,LOW);
  delay(200);
  */
  //toned buzzer work
  //tone(BUZZER, 3000);
  //delay(300);
  //noTone(BUZZER);

  for(int i = 0; i < 8; i++)
  {
    tone(BUZZER, abc[i], 800); // abc[i] tone sound for 0.5 second
    delay(800);
  }
  
  //switch and buzzer work
  /*
  buttonState = digitalRead(TRIGGER);
  Serial.println(buttonState);
  //filter out any noise by setting a time buffer
  if ( (millis() - lastDebounceTime) > debounceDelay) {
    if (buttonState == LOW){
      digitalWrite(BUZZER,HIGH);
      delay(100);
      digitalWrite(BUZZER,LOW);
      lastDebounceTime = millis();
    }    
  }
  */
  
  /*
      //sample the state of the button - is it pressed or not?
  buttonState = digitalRead(TRIGGER);
  Serial.println(buttonState);
  //filter out any noise by setting a time buffer
  if ( (millis() - lastDebounceTime) > debounceDelay) {

    //if the button has been pressed, lets toggle the LED from "off to on" or "on to off"
    if ( (buttonState == LOW) && (!isTriggerPulled) ) {
        command += 1;
        IrSender.sendNEC(player2Address,command,0);
        isTriggerPulled = true;
        tone(BUZZER, 3000, 200);
      //digitalWrite(LED, HIGH); //turn LED on
      //ledState = -ledState; //now the LED is on, we need to change the state
      lastDebounceTime = millis(); //set the current time
      isTriggerPulled = false;
      //play some music
    }
    else if ( (buttonState == LOW) && (ledState > 0) ) {

      //digitalWrite(LED, LOW); //turn LED off
      //ledState = -ledState; //now the LED is off, we need to change the state
      lastDebounceTime = millis(); //set the current time
    }

  }//close if(time buffer)
  */
  //delay(1000);
}
