//#define MARK_EXCESS_MICROS  -10
#include <IRremote.hpp> // >v3.0.0
#include <Wire.h>
#include <FastLED.h>

#define LED_PIN     2
#define NUM_LEDS    7
CRGB leds[NUM_LEDS];

#define PACKET_LEN 20
#define DEVICE_ID 'B'

char sequenceNum;
char ackPacket[] = {'A','C','K'};
int ackPacketLen = 3;
const long timeout = 1500;
unsigned long previousTime = 0;
char keepAliveMessage[] = {'K','E','E','P','A','L','I','V','E'};

//send dummyPacket to relay keepalive
uint32_t dummyPacketDuration = 2000000;
uint32_t dummyPacketCount = 0;

#define IR  5
#define BUZZER   A3
int LED_BAR[] = {3, 4};
uint16_t player1Address = 0x0102;
uint16_t player2Address = 0x0103;

uint32_t prevShotTIme;
bool isShot = false;
uint8_t command;
int16_t hit = 1;

int16_t health = 100;

bool isHealthUpdated = false;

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

void setup()  
{  
  Serial.begin(115200); //initialize serial connection to print on the Serial Monitor of the Arduino IDE
  pinMode(BUZZER,OUTPUT);
  pinMode(LED_BAR[0],OUTPUT);
  pinMode(LED_BAR[1],OUTPUT);
  //pinMode(LED_BAR[2],OUTPUT);
  IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
  
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(16);
  leds[0] = CRGB ( 255, 0, 0);
  leds[1] = CRGB ( 255, 0, 0);
  leds[2] = CRGB ( 255, 255, 0);
  leds[3] = CRGB ( 255, 255, 0);
  leds[4] = CRGB ( 0, 255, 0);
  FastLED.show();
  
  sequenceNum = '0';
  
  while(true) {
    if(Serial.available() && Serial.read() == 'h') {
      respHandshake();
      break;
    }
  }
}  

void lightPattern(int16_t health){
  if(health > 80){
    //show 5 leds
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 255, 0, 0);
    leds[2] = CRGB ( 255, 255, 0);
    leds[3] = CRGB ( 255, 255, 0);
    leds[4] = CRGB ( 0, 255, 0);
    FastLED.show();
  }else if (health > 60 && health <= 80){
    //show 4 leds
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 255, 0, 0);
    leds[2] = CRGB ( 255, 255, 0);
    leds[3] = CRGB ( 255, 255, 0);
    leds[4] = CRGB ( 0, 0, 0);
    FastLED.show();
  }else if (health > 40 && health <= 60){
    //show 3 leds
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 255, 0, 0);
    leds[2] = CRGB ( 255, 255, 0);
    leds[3] = CRGB ( 0, 0, 0);
    leds[4] = CRGB ( 0, 0, 0);
    FastLED.show();
  }else if (health > 20 && health <= 40){
    //show 2 leds
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 255, 0, 0);
    leds[2] = CRGB ( 0, 0, 0);
    leds[3] = CRGB ( 0, 0, 0);
    leds[4] = CRGB ( 0, 0, 0);
    FastLED.show();
  }else if (health > 0 && health <= 20){
    //show 1 leds
    leds[0] = CRGB ( 255, 0, 0);
    leds[1] = CRGB ( 0, 0, 0);
    leds[2] = CRGB ( 0, 0, 0);
    leds[3] = CRGB ( 0, 0, 0);
    leds[4] = CRGB ( 0, 0, 0);
    FastLED.show();
  }else{
    //refill all led as rebirth is instantaneous
    leds[0] = CRGB ( 0, 0, 0);
    leds[1] = CRGB ( 0, 0, 0);
    leds[2] = CRGB ( 0, 0, 0);
    leds[3] = CRGB ( 0, 0, 0);
    leds[4] = CRGB ( 0, 0, 0);
    FastLED.show();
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
  if(Serial.available())
  {
    int value = Serial.read();
    if(value == 'h') {
      respHandshake();
    } else if (value <= 100) {
      health = value;
      lightPattern(health);
    }
  }
  dummyPacketCount++;
  if(dummyPacketCount == dummyPacketDuration){
    //Serial.println("send dummyPacket");
    deliverMsgPacket(keepAliveMessage,9);
    dummyPacketCount = 0; 
  }
  
  isHealthUpdated = false;
  if (IrReceiver.decode()) {

    //Serial.println("Received something...");    
    //IrReceiver.printIRResultShort(&Serial);
    //IrReceiver.printIRResultRawFormatted(&Serial, true); // Prints a summary of the received data
    //Serial.println();
    //IrReceiver.resume(); // Important, enables to receive the next IR signal

    if (IrReceiver.decodedIRData.address == player1Address) {
      // set isSHot to true to trigger vibration routine
      isShot = true;
      command = IrReceiver.decodedIRData.command;
      //has_ack = false; 
      
      //send hit data
      char data[2];
      data[0] = (hit >> 8) & 0xff;
      data[1] = hit & 0xff;
      deliverDataPacket(data, 2);
      flipSequenceNum();

      //playLED
      
      playLEDBuzzer();        
      isShot = false;
  
      //Serial.println(F("number of registered shots:"));
      //Serial.println(hit);
      //Serial.println(F("number of gunshots:"));
      //Serial.println(command);
    }  

    
    //IrReceiver.resume();
    //delay(200);
    IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
  }  
}  
