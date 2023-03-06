#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#define PACKET_LEN 20

char sequenceNum; //for packet handling
char ackPacket[] = {'A','C','K'};
int ackPacketLen = 3;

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
//for imu with address 0x98
//for player 1

/*
const float biasAccelX = 0.14; 
const float biasAccelY = -0.10;
const float biasAccelZ = 0.18;
const float biasGyroX = -0.01;
const float biasGyroY = 0.08;
const float biasGyroZ = -0.00;
*/
//for imu with address 0x68
//for player 2 
/*
const float biasAccelX = 0.30; 
const float biasAccelY = 0.30;
const float biasAccelZ = -1.15;
const float biasGyroX = 0.02;
const float biasGyroY = -0.05;
const float biasGyroZ = 0.00;  
*/

float elapsedTime, currentTime, previousTime;
uint32_t prevTime;
//in microseconds
//1/50 * 1000000
uint32_t sampleDuration = 20000;

#define WINDOW_SIZE 35
/*
float accelXArray[WINDOW_SIZE] = {0);
float accelYArray[WINDOW_SIZE] = {0};
float accelZArray[WINDOW_SIZE] = {0};
float gyroXArray[WINDOW_SIZE] = {0);
float gyroYArray[WINDOW_SIZE] = {0};
float gyroZArray[WINDOW_SIZE] = {0};
*/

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

int16_t dataCollection[100][6];
bool dataPrinting = false;
bool isCollectingData = false;
int16_t dataCollectionCount = 0;
int time = 0;

void calibrateIMU(void) {

  while (c < numCalibrate) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    AccX = a.acceleration.x;
    AccY = a.acceleration.y;
    AccZ = a.acceleration.z;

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
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    
    GyroX = g.gyro.x;
    GyroY = g.gyro.y;
    GyroZ = g.gyro.z;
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
  /***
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
  ***/
}

void deliverDataPacket(char data[], int dataLen) { //max data size is 17
  char packet[PACKET_LEN];
  packet[0] = 'C'; //device ID
  packet[1] = sequenceNum;
  
  for (int i = 0; i < dataLen; i++) { //append data
      packet[i+2] = data[i];
  }

  for (int i = dataLen + 2; i < PACKET_LEN - 1; i++) { //append padding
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
  while(true) {
    deliverDataPacket(ackPacket, ackPacketLen);
    delay(100);
    while(true) {
      if(Serial.available()) { //handshake success
        int value = Serial.read();
        if(value == 'A') {
          return;
        } else if (value == 'H') { //handshake reinitiated by laptop
          deliverDataPacket(ackPacket, ackPacketLen); //resend ack packet
          delay(100);
        }
      }
    }
  }
}

void flipSequenceNum() {
  sequenceNum = (sequenceNum=='0') ? '1' : '0';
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

  calibrateIMU();
  
	delay(100);
  /*
  sequenceNum = '0';
  while(true) {
    if(Serial.available() && Serial.read() == 'H') {
      respHandshake();
      break;
    }
  }
  */
  prevTime = micros();
}

void loop() {
	/* Get new sensor events with the readings */
	//sensors_event_t a, g, temp;
	//mpu.getEvent(&a, &g, &temp);

  //getting data
  /*
  currAccX = a.acceleration.x;
  currAccY = a.acceleration.y;
  currAccZ = a.acceleration.z;
  currGyroX = g.gyro.x;
  currGyroY = g.gyro.y;
  currGyroZ = g.gyro.z;
  */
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
  /*
  processedAccX = currAccX - biasAccelX;
  processedAccY = currAccY - biasAccelY;
  processedAccZ = currAccZ - biasAccelZ;
  processedGyroX = currGyroX - biasGyroX;
  processedGyroY = currGyroY - biasGyroY;
  processedGyroZ = currGyroZ - biasGyroZ;
  */
  
  processedAccX = currAccX;
  processedAccY = currAccY;
  processedAccZ = currAccZ;
  processedGyroX = currGyroX;
  processedGyroY = currGyroY;
  processedGyroZ = currGyroZ;
  
  /*
  accelXArray[windowCounter] = processedAccX;
  accelYArray[windowCounter] = processedAccY;
  accelZArray[windowCounter] = processedAccZ;
  gyroXArray[windowCounter] = processedGyroX;
  gyroYArray[windowCounter] = processedGyroY;
  gyroZArray[windowCounter] = processedGyroZ;
  */
  if(isCollectingData){
    //collecting data
    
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
    
    dataCollectionCount++;
    if(dataCollectionCount == 90){
      Serial.println(" ");
      dataCollectionCount = 0;
      isCollectingData = false;  
    }
  }else{
    //action thresholding
    if(windowCounter < 5){
      accelXSumOld += processedAccX;
      accelYSumOld += processedAccY;
      accelZSumOld += processedAccZ;
      /*
      Serial.print(accelXSumOld);
      Serial.print(",");
      Serial.print(accelYSumOld);
      Serial.print(",");
      Serial.print(accelZSumOld);
      Serial.print(",");
      Serial.println("");
      */
    }else if (windowCounter >= 5 && windowCounter < 10){
      accelXSumNew += processedAccX;
      accelYSumNew += processedAccY;
      accelZSumNew += processedAccZ;
      /*
      Serial.print(accelXSumNew);
      Serial.print(",");
      Serial.print(accelYSumNew);
      Serial.print(",");
      Serial.print(accelZSumNew);
      Serial.print(",");
      Serial.println("");    
      */
    }else if (windowCounter == 10){
      value = abs((accelXSumNew - accelXSumOld)/5) + abs((accelYSumNew - accelYSumOld)/5) + abs((accelZSumNew - accelZSumOld)/5);      
      
      //Serial.print("value: ");
      //Serial.print(value);
      //Serial.println(""); 
      
      if(value > threshold){
        //Serial.println("action detected!");
        //Serial.println("//////////////////////////////////////////////////////////");
        isCollectingData = true;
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
  }

  
	//Print out the values 
	
	//Serial.print("Acceleration X: ");
  /*
	Serial.print(currAccX);
	Serial.print(",");
	Serial.print(currAccY);
	Serial.print(",");
	Serial.print(currAccZ);
  Serial.print(",");
	*/
	//Serial.println(" m/s^2");
  
  /*
  Serial.print("Processed Acceleration X: ");
  Serial.print(processedAccX);
  Serial.print(", Y: ");
  Serial.print(processedAccY);
  Serial.print(", Z: ");
  Serial.print(processedAccZ);
  Serial.println(" m/s^2");
  */
  
	//Serial.print("Rotation X: ");
  /*
	Serial.print(currGyroX);
	Serial.print(",");
	Serial.print(currGyroY);
	Serial.print(",");
	Serial.print(currGyroZ);
	*/
	//Serial.println("");
  
  /***
  Serial.print("Processed Rotation X: ");
  Serial.print(processedGyroX);
  Serial.print(", Y: ");
  Serial.print(processedGyroY);
  Serial.print(", Z: ");
  Serial.print(processedGyroZ);
  Serial.println(" rad/s");
  ***/

	//Serial.println("");
  /*
  if(Serial.available() && Serial.read() == 'H') {
    respHandshake();
  }

  char data[12];
  data[0] = (accelXSum >> 8) & 0xff;
  data[1] = accelXSum & 0xff;
  data[2] = (accelYSum >> 8) & 0xff;
  data[3] = accelYSum & 0xff;
  data[4] = (accelZSum >> 8) & 0xff;
  data[5] = accelZSum & 0xff;
  data[6] = (gyroXSum >> 8) & 0xff;
  data[7] = gyroXSum & 0xff;
  data[8] = (gyroYSum >> 8) & 0xff;
  data[9] = gyroYSum & 0xff;
  data[10] = (gyroZSum >> 8) & 0xff;
  data[11] = gyroZSum & 0xff;
  deliverDataPacket(data, 12);
  */
  //delay(100);
  //Serial.print("time taken for this loop");
  //Serial.println(micros() - prevTime);
  //prevTime = micros();

  //Serial.print("test ");
  //Serial.println(test);
  
  //printing time + copying accel & gyro value + correcting bias takes roughly
  //3300 microseconds
  //limit is 20000 microseconds for 50Hz
  /*
  if(micros() - prevTime > sampleDuration + 100){
    while(true){
        Serial.print("GG");
    }
  }
  //Serial.print("time taken for this loop");
  //Serial.println(micros() - prevTime);
  */
  //keep loopo at 50Hz if it runs too fast
  //while(micros() - prevTime < sampleDuration);

  //if(!isCollectingData){
  time = micros() - prevTime;
  if(micros() - prevTime > sampleDuration + 100){
    while(true){
        Serial.println(time);
    }
  }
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

void WhoAmI(){
  uint8_t waiByte;                                    // Data will go here
  MPU6050_Read(MPU6050_WHO_AM_I, &waiByte);           // Get data
  Serial.print(F("Device WhoAmI reports as: 0x"));    // 
  Serial.println(waiByte,HEX);                        // Report WhoAmI data
  }

void MPU6050_Read(int address,uint8_t *data){            // Read from MPU6050. Needs register address, data array
  int size = sizeof(*data);                              //
  Wire.beginTransmission(MPU6050_I2C_ADDRESS);           // Begin talking to MPU6050
  Wire.write(address);                                   // Set register address
  Wire.endTransmission(false);                           // Hold the I2C-bus
  Wire.requestFrom(MPU6050_I2C_ADDRESS, size, true);     // Request bytes, release I2C-bus after data read
  int i = 0;                                             //
  while(Wire.available()){                               //
    data[i++]=Wire.read();                               // Add data to array
  }
}
