#include <IRremote.hpp>
#include <FastLED.h>
#define PACKET_LEN 20
#define DEVICE_ID 'A'

//bluetooth variables
char sequenceNum;
char ackPacket[] = {'A','C','K'};
int ackPacketLen = 3;
const long timeout = 1500;
unsigned long previousTime = 0;
char keepAliveMessage[] = {'K','E','E','P','A','L','I','V','E'};

//send dummyPacket to relay keepalive
uint32_t dummyPacketDuration = 2000000;
uint32_t dummyPacketCount = 0;

//gun variables
#define TRIGGER     4 // actually an input trigger
#define LED         13

#define IR          2
#define BUZZER      3

//LED strip variables
#define LED_PIN     5
#define NUM_LEDS    7
CRGB leds[NUM_LEDS];

uint16_t player1Address = 0x0102;
uint16_t player2Address = 0x0103;
int16_t shoot = 1;
int16_t magCount = 6;

int buttonState = LOW; 
int ledState = -1; 

long lastDebounceTime = 0;  
long debounceDelay = 50;

bool isTriggerPulled = false;
bool isReload = true;

// An IRsend instance is used to send data
IRsend sender;

//do re mi fa so
int sound[] = {262, 294, 330, 370, 392, 440, 494, 523};

void deliverMsgPacket(char data[], int dataLen) { //max data size is 16 bytes
  char packet[PACKET_LEN];
  packet[0] = 'Z';
  packet[1] = 'Z';
  packet[2] = 'Z';
  packet[3] = DEVICE_ID;
  packet[4] = sequenceNum;
  packet[5] = 'M';
  
  for (int i = 0; i < dataLen; i++) { //append data
      packet[i+6] = data[i];
  }

  for (int i = dataLen + 6; i < PACKET_LEN - 1; i++) { //append padding
      packet[i] = '0';
  }
  
  char checksum = 0;
  for (int i = 0; i < PACKET_LEN - 1; i++) { //calculate checksum
      checksum ^= packet[i];
  }
  
  packet[PACKET_LEN - 1] = checksum; //append checksum
  Serial.write(packet, PACKET_LEN);
}

void deliverDataPacket(char data[], int dataLen) { //max data size is 16 bytes
  char packet[PACKET_LEN];
  packet[0] = 'Z';
  packet[1] = 'Z';
  packet[2] = 'Z';
  packet[3] = DEVICE_ID;
  packet[4] = sequenceNum;
  packet[5] = 'D';
  
  for (int i = 0; i < dataLen; i++) { //append data
      packet[i+6] = data[i];
  }

  for (int i = dataLen + 6; i < PACKET_LEN - 1; i++) { //append padding
      packet[i] = '0';
  }
  
  char checksum = 0;
  for (int i = 0; i < PACKET_LEN - 1; i++) { //calculate checksum
      checksum ^= packet[i];
  }
  
  packet[PACKET_LEN - 1] = checksum; //append checksum
  Serial.write(packet, PACKET_LEN);
}

void respHandshake() {
  delay(100);
  deliverMsgPacket(ackPacket, ackPacketLen);
  while(true) {
    if(Serial.available()) { //handshake success
      int value = Serial.read();
      if(value == 'k') {
        return;
      } else if (value == 'h') { //handshake reinitiated by laptop
        delay(100);
        deliverMsgPacket(ackPacket, ackPacketLen); //resend ack packet
      }
    }
  }
}

void flipSequenceNum() {
  sequenceNum = (sequenceNum=='0') ? '1' : '0';
}

void deliverLosslessData(char data[], int dataLen) {
  previousTime = millis();
  deliverDataPacket(data, dataLen);
  delay(100);
  while(true) {
    if(Serial.available()) {
      int value = Serial.read();
      if(value == 'k') {
        return;
      } else if (value == 'h') {
        respHandshake();
      }
    } else if (timeout < (millis() - previousTime)) { //if timeout
      deliverDataPacket(data, dataLen);
      delay(100);
      previousTime = millis();
    }
  }
}

void ammoCountEffects(int16_t magCount){
  switch(magCount){
    case 6:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 255, 0, 0);
      leds[2] = CRGB ( 255, 69, 0);
      leds[3] = CRGB ( 255, 69, 0);
      leds[4] = CRGB ( 0, 255, 0);
      leds[5] = CRGB ( 0, 255, 0);
      FastLED.show();
      break;
    case 5:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 255, 0, 0);
      leds[2] = CRGB ( 255, 69, 0);
      leds[3] = CRGB ( 255, 69, 0);
      leds[4] = CRGB ( 0, 255, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 4:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 255, 0, 0);
      leds[2] = CRGB ( 255, 69, 0);
      leds[3] = CRGB ( 255, 69, 0);
      leds[4] = CRGB ( 0, 0, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 3:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 255, 0, 0);
      leds[2] = CRGB ( 255, 69, 0);
      leds[3] = CRGB ( 0, 0, 0);
      leds[4] = CRGB ( 0, 0, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 2:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 255, 0, 0);
      leds[2] = CRGB ( 0, 0, 0);
      leds[3] = CRGB ( 0, 0, 0);
      leds[4] = CRGB ( 0, 0, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 1:
      leds[0] = CRGB ( 255, 0, 0);
      leds[1] = CRGB ( 0, 0, 0);
      leds[2] = CRGB ( 0, 0, 0);
      leds[3] = CRGB ( 0, 0, 0);
      leds[4] = CRGB ( 0, 0, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;
    case 0:
      leds[0] = CRGB ( 0, 0, 0);
      leds[1] = CRGB ( 0, 0, 0);
      leds[2] = CRGB ( 0, 0, 0);
      leds[3] = CRGB ( 0, 0, 0);
      leds[4] = CRGB ( 0, 0, 0);
      leds[5] = CRGB ( 0, 0, 0);
      FastLED.show();
      break;     
  }
}

void setup(){ 
    Serial.begin(115200);
    pinMode(TRIGGER, INPUT);
    pinMode(LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    IrSender.begin(IR);
  
    sequenceNum = '0';

    FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(16);
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 255, 0, 0);
    leds[2] = CRGB ( 255, 69, 0);
    leds[3] = CRGB ( 255, 69, 0);
    leds[4] = CRGB ( 0, 255, 0);
    leds[5] = CRGB ( 0, 255, 0);
    FastLED.show();
    
    while(true) {
      if(Serial.available() && Serial.read() == 'h') {
        respHandshake();
        break;
      }
    }
    
}

void loop()
{
  if(Serial.available()) {
    int value = Serial.read();
    if(value == 'h'){
      respHandshake();
    }else if (value <= 6){
      magCount = value;
      ammoCountEffects(magCount);
    }
  }
  dummyPacketCount++;
  if(dummyPacketCount == dummyPacketDuration){
    deliverMsgPacket(keepAliveMessage,9);
    dummyPacketCount = 0; 
  }
  
  buttonState = digitalRead(TRIGGER);
  if ( (millis() - lastDebounceTime) > debounceDelay) {
    if ( (buttonState == HIGH) && (!isTriggerPulled) ) {
      if(magCount > 0){
        IrSender.sendNEC(player1Address,shoot,0);
        tone(BUZZER, sound[3]);
        delay(400);
        noTone(BUZZER);
      }else{
        tone(BUZZER,3000);
        delay(500);
        noTone(BUZZER);
      }

      char data[2];
      data[0] = (shoot >> 8) & 0xff;
      data[1] = shoot & 0xff;
      deliverDataPacket(data, 2);
      flipSequenceNum();

      isTriggerPulled = true;
      
      lastDebounceTime = millis(); 
      isTriggerPulled = false;
    }
    lastDebounceTime = millis();
  }
}
