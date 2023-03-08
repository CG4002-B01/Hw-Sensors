#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#define PACKET_LEN 20
#define DEVICE_ID 'C'

char sequenceNum; //for packet handling
char ackPacket[] = {'A','C','K'};
int ackPacketLen = 3;
char keepAliveMessage[] = {'K','E','E','P','A','L','I','V','E'};

Adafruit_MPU6050 mpu;

#define MPU6050_I2C_ADDRESS 0x68   // Default MPU-6050 address
#define MPU6050_WHO_AM_I 0x75      // R Who am I address

int16_t AccX, AccY, AccZ;
int16_t GyroX, GyroY, GyroZ;
int16_t AccErrorX, AccErrorY, AccErrorZ, GyroErrorX, GyroErrorY, GyroErrorZ;
int16_t currAccX, currAccY, currAccZ, currGyroX, currGyroY, currGyroZ;
int16_t processedAccX, processedAccY, processedAccZ, processedGyroX, processedGyroY, processedGyroZ;

int c = 0;
int numCalibrate = 200;

//for player 1
/*
const int16_t biasAccelX = -110; 
const int16_t biasAccelY = -19;
const int16_t biasAccelZ = 95;
const int16_t biasGyroX = -110;
const int16_t biasGyroY = -23;
const int16_t biasGyroZ = -149;
*/

//for player 2 
const int16_t biasAccelX = -85; 
const int16_t biasAccelY = -77;
const int16_t biasAccelZ = -33;
const int16_t biasGyroX = -87;
const int16_t biasGyroY = -80;
const int16_t biasGyroZ = 55;  


float elapsedTime, currentTime, previousTime;
uint32_t prevTime;
//in microseconds
//1/50 * 1000000
uint32_t sampleDuration = 20000;

//send dummyPacket to relay
uint32_t dummyPacketDuration = 75;
uint32_t dummyPacketCount = 0;

int16_t accelXSumOld = 0;
int16_t accelYSumOld = 0;
int16_t accelZSumOld = 0;
int16_t accelXSumNew = 0;
int16_t accelYSumNew = 0;
int16_t accelZSumNew = 0;

int16_t windowSize = 8;
int16_t windowCounter = 0;
int16_t value = 0;
int16_t threshold = 3500;

bool isCollectingData = false;
int16_t dataCollectionCount = 0;
int time = 0;

void calibrateIMU(void) {

  while (c < numCalibrate) {

    
    //sensors_event_t a, g, temp;
    //mpu.getEvent(&a, &g, &temp);

    Wire.beginTransmission(MPU6050_I2C_ADDRESS);
    Wire.write(0x3B);                         // ACCEL_XOUT_H, start reading and increment the address from here
    Wire.endTransmission();
    Wire.requestFrom(MPU6050_I2C_ADDRESS, 14);
    
    AccX = Wire.read() << 8 | Wire.read();
    AccY = Wire.read() << 8 | Wire.read();
    AccZ = Wire.read() << 8 | Wire.read();

    AccErrorX = AccErrorX + AccX;
    AccErrorY = AccErrorY + AccY;
    AccErrorZ = AccErrorZ + AccZ;
 
    c++;
  }
  //Divide the sum by 200 to get the error value
  AccErrorX = AccErrorX / numCalibrate;
  AccErrorY = AccErrorY / numCalibrate;
  AccErrorZ = AccErrorZ / numCalibrate;
  c = 0;
  // Read gyro values 200 times
  while (c < numCalibrate) {
    //sensors_event_t a, g, temp;
    ///mpu.getEvent(&a, &g, &temp);

    Wire.beginTransmission(MPU6050_I2C_ADDRESS);
    Wire.write(0x3B);                         // ACCEL_XOUT_H, start reading and increment the address from here
    Wire.endTransmission();
    Wire.requestFrom(MPU6050_I2C_ADDRESS, 14);
    
    GyroX = Wire.read() << 8 | Wire.read();
    GyroY = Wire.read() << 8 | Wire.read();
    GyroZ = Wire.read() << 8 | Wire.read();
    // Sum all readings
    GyroErrorX = GyroErrorX + GyroX;
    GyroErrorY = GyroErrorY + GyroY;
    GyroErrorZ = GyroErrorZ + GyroZ;
    c++;
  }
  //Divide the sum by 200 to get the error value
  GyroErrorX = GyroErrorX / numCalibrate;
  GyroErrorY = GyroErrorY / numCalibrate;
  GyroErrorZ = GyroErrorZ / numCalibrate;
  // Print the error values on the Serial Monitor
  
  Serial.print("AccErrorX: ");
  Serial.println(AccErrorX);
  Serial.print("AccErrorY: ");
  Serial.println(AccErrorY);
  Serial.print("AccErrorZ: ");
  Serial.println(AccErrorZ);
  Serial.print("GyroErrorX: ");
  Serial.println(GyroErrorX);
  Serial.print("GyroErrorY: ");
  Serial.println(GyroErrorY);
  Serial.print("GyroErrorZ: ");
  Serial.println(GyroErrorZ);
  
}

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

void setup(void) {
	Serial.begin(115200);
  //WhoAmI();
	// Try to initialize!
	if (!mpu.begin()) {
		//Serial.println("Failed to find MPU6050 chip");
		while (1) {
		  delay(10);
      //WhoAmI(); 
		}
	}
	//Serial.println("MPU6050 Found!");
  //WhoAmI();

	// set accelerometer range to +-8G
	mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

	// set gyro range to +- 500 deg/s
	mpu.setGyroRange(MPU6050_RANGE_500_DEG);

	// set filter bandwidth to 21 Hz
	mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  //calibrateIMU();
  
	delay(100);

  sequenceNum = '0';
  
  while(true) {
    if(Serial.available() && Serial.read() == 'h') {
      respHandshake();
      break;
    }
  }
  
  
  prevTime = micros();
}

void loop() {
  if(Serial.available() && Serial.read() == 'h') {
    respHandshake();
  }
	
	/* Get new sensor events with the readings */
	//sensors_event_t a, g, temp;
	//mpu.getEvent(&a, &g, &temp);

  //getting data

  Wire.beginTransmission(MPU6050_I2C_ADDRESS);
  Wire.write(0x3B);                         // ACCEL_XOUT_H, start reading and increment the address from here
  Wire.endTransmission();
  Wire.requestFrom(MPU6050_I2C_ADDRESS, 14);

  currAccX = Wire.read() << 8 | Wire.read();
  currAccY = Wire.read() << 8 | Wire.read();
  currAccZ = Wire.read() << 8 | Wire.read();

  //temp = Wire.read() << 8 | Wire.read();

  currGyroX = Wire.read() << 8 | Wire.read();
  currGyroY = Wire.read() << 8 | Wire.read();
  currGyroZ = Wire.read() << 8 | Wire.read();

  //processing offsets
  processedAccX = currAccX - biasAccelX;
  processedAccY = currAccY - biasAccelY;
  processedAccZ = currAccZ - biasAccelZ;
  processedGyroX = currGyroX - biasGyroX;
  processedGyroY = currGyroY - biasGyroY;
  processedGyroZ = currGyroZ - biasGyroZ;
  
  if(isCollectingData){
    //collecting data

    
    char data[12];
    data[0] = (currAccX >> 8) & 0xff;
    data[1] = currAccX & 0xff;
    data[2] = (currAccY >> 8) & 0xff;
    data[3] = currAccY & 0xff;
    data[4] = (currAccZ >> 8) & 0xff;
    data[5] = currAccZ & 0xff;
    data[6] = (currGyroX >> 8) & 0xff;
    data[7] = currGyroX & 0xff;
    data[8] = (currGyroY >> 8) & 0xff;
    data[9] = currGyroY & 0xff;
    data[10] = (currGyroZ >> 8) & 0xff;
    data[11] = currGyroZ & 0xff;
    //needed
  
    deliverDataPacket(data, 12);
    
    /*
    Serial.print(currAccX);
    Serial.print(",");
    Serial.print(currAccY);
    Serial.print(",");
    Serial.print(currAccZ);
    Serial.print(",");
    Serial.print(currGyroX);
    Serial.print(",");
    Serial.print(currGyroY);
    Serial.print(",");
    Serial.print(currGyroZ);
    Serial.println("");  
    */
    dataCollectionCount++;
    if(dataCollectionCount == 90){
      //Serial.println(" ");
      dataCollectionCount = 0;
      isCollectingData = false;  
    }
  }else{
     dummyPacketCount++;
     //Serial.println(dummyPacketCount);
    
    //action thresholding
    if(windowCounter < 5){
      accelXSumOld += processedAccX;
      accelYSumOld += processedAccY;
      accelZSumOld += processedAccZ;
    }else if (windowCounter >= 5 && windowCounter < 10){
      accelXSumNew += processedAccX;
      accelYSumNew += processedAccY;
      accelZSumNew += processedAccZ;
    }else if (windowCounter == 10){
      value = abs((accelXSumNew - accelXSumOld)/5) + abs((accelYSumNew - accelYSumOld)/5) + abs((accelZSumNew - accelZSumOld)/5);      
      if(value > threshold){
        isCollectingData = true;
        dummyPacketCount = 0;
      }
      windowCounter = 0;
      accelXSumOld = 0;
      accelYSumOld = 0;
      accelZSumOld = 0; 
      accelXSumNew = 0;
      accelYSumNew = 0;
      accelZSumNew = 0; 
    }
    windowCounter += 1;

    if(dummyPacketCount == dummyPacketDuration){
      //Serial.println("send dummyPacket");
      deliverMsgPacket(keepAliveMessage,9);
      dummyPacketCount = 0; 
    }
    
  }

  //if(!isCollectingData){
  time = micros() - prevTime;
  /*
  if(micros() - prevTime > sampleDuration + 100){
    while(true){
        Serial.println(time);
    }
  }
  */
  //Serial.print("time taken for this loop");
  //Serial.println(micros() - prevTime);

  //keep loopo at 50Hz if it runs too fast
  while(micros() - prevTime < sampleDuration);
  //}
  //if(isCollectingData){
  //  dataPrinting = false;
  //}

  prevTime = micros();
   
}
