#include <IRremote.hpp>

#define TRIGGER     4 // actually an input trigger
#define LED         13
//5 is for player 1 gun while player 2 gun is 2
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

void setup(){ 
    Serial.begin(115200);
    pinMode(TRIGGER, INPUT);
    pinMode(LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    IrSender.begin(IR);
}

void loop()
{

      //sample the state of the button - is it pressed or not?
  buttonState = digitalRead(TRIGGER);
  Serial.println(buttonState);
  //filter out any noise by setting a time buffer
  if ( (millis() - lastDebounceTime) > debounceDelay) {

    //if the button has been pressed, lets toggle the LED from "off to on" or "on to off"
    if ( (buttonState == LOW) && (!isTriggerPulled) ) {
        command += 1;
        IrSender.sendNEC(player1Address,command,0);
        isTriggerPulled = true;
        tone(BUZZER, 3000);
        delay(200);
        noTone(BUZZER);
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
  //delay(1000);
}
