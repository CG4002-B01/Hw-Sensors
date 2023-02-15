#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

#define MPU6050_I2C_ADDRESS 0x68   // Default MPU-6050 address
#define MPU6050_WHO_AM_I 0x75      // R Who am I address


float AccX, AccY, AccZ;
float GyroX, GyroY, GyroZ;
float AccErrorX, AccErrorY, AccErrorZ, GyroErrorX, GyroErrorY, GyroErrorZ;
float currAccX, currAccY, currAccZ, currGyroX, currGyroY, currGyroZ;
float processedAccX, processedAccY, processedAccZ, processedGyroX, processedGyroY, processedGyroZ;

int c = 0;
int numCalibrate = 200;
//for imu with address 0x98
//for player 1

const float biasAccelX = 0.14; 
const float biasAccelY = -0.10;
const float biasAccelZ = 0.18;
const float biasGyroX = -0.01;
const float biasGyroY = 0.08;
const float biasGyroZ = -0.00;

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

float accelXSum = 0;
float accelYSum = 0;
float accelZSum = 0;
float gyroXSum = 0;
float gyroYSum = 0;
float gyroZSum = 0;

int windowCounter = 0;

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

void setup(void) {
	Serial.begin(115200);
  //WhoAmI();
	// Try to initialize!
	if (!mpu.begin()) {
		Serial.println("Failed to find MPU6050 chip");
		while (1) {
		  delay(10);
      WhoAmI(); 
		}
	}
	Serial.println("MPU6050 Found!");
  WhoAmI();
  
	// set accelerometer range to +-8G
	mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

	// set gyro range to +- 500 deg/s
	mpu.setGyroRange(MPU6050_RANGE_500_DEG);

	// set filter bandwidth to 21 Hz
	mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  calibrateIMU();
  
	delay(100);
  prevTime = micros();
}

void loop() {
	/* Get new sensor events with the readings */
	sensors_event_t a, g, temp;
	mpu.getEvent(&a, &g, &temp);

  //getting data
  currAccX = a.acceleration.x;
  currAccY = a.acceleration.y;
  currAccZ = a.acceleration.z;
  currGyroX = g.gyro.x;
  currGyroY = g.gyro.y;
  currGyroZ = g.gyro.z;
  
  //processing offsets
  processedAccX = currAccX - biasAccelX;
  processedAccY = currAccY - biasAccelY;
  processedAccZ = currAccZ - biasAccelZ;
  processedGyroX = currGyroX - biasGyroX;
  processedGyroY = currGyroY - biasGyroY;
  processedGyroZ = currGyroZ - biasGyroZ;

  /*
  accelXArray[windowCounter] = processedAccX;
  accelYArray[windowCounter] = processedAccY;
  accelZArray[windowCounter] = processedAccZ;
  gyroXArray[windowCounter] = processedGyroX;
  gyroYArray[windowCounter] = processedGyroY;
  gyroZArray[windowCounter] = processedGyroZ;
  */
  accelXSum += processedAccX;
  accelYSum += processedAccY;
  accelZSum += processedAccZ;
  gyroXSum += processedGyroX;
  gyroYSum += processedGyroY;
  gyroZSum += processedGyroZ;
  

  windowCounter += 1;
  //Serial.print("windowCOunter: ");
  //Serial.println(windowCounter);
  if(windowCounter == WINDOW_SIZE - 1){
    windowCounter = 0;
    
    //calculating average
    accelXSum = accelXSum/WINDOW_SIZE;
    accelYSum = accelYSum/WINDOW_SIZE;
    accelZSum = accelZSum/WINDOW_SIZE;
    gyroXSum = gyroXSum/WINDOW_SIZE;
    gyroYSum = gyroYSum/WINDOW_SIZE;
    gyroZSum = gyroZSum/WINDOW_SIZE;
    
    Serial.print("Average Acceleration X: ");
    Serial.print(accelXSum);
    Serial.print(", Y: ");
    Serial.print(accelYSum);
    Serial.print(", Z: ");
    Serial.print(accelZSum);
    Serial.println(" m/s^2");    
    //send data to ultra96

    //resetting variables
    accelXSum = 0;
    accelYSum = 0;
    accelZSum = 0;
    gyroXSum = 0;
    gyroYSum = 0;
    gyroZSum = 0;
  }
  
	//Print out the values 
	/***
	Serial.print("Acceleration X: ");
	Serial.print(currAccX);
	Serial.print(", Y: ");
	Serial.print(currAccY);
	Serial.print(", Z: ");
	Serial.print(currAccZ);
	Serial.println(" m/s^2");
  ***/
  
  Serial.print("Processed Acceleration X: ");
  Serial.print(processedAccX);
  Serial.print(", Y: ");
  Serial.print(processedAccY);
  Serial.print(", Z: ");
  Serial.print(processedAccZ);
  Serial.println(" m/s^2");
  
  /***
	Serial.print("Rotation X: ");
	Serial.print(currGyroX);
	Serial.print(", Y: ");
	Serial.print(currGyroY);
	Serial.print(", Z: ");
	Serial.print(currGyroZ);
	Serial.println(" rad/s");
  ***/
  /***
  Serial.print("Processed Rotation X: ");
  Serial.print(processedGyroX);
  Serial.print(", Y: ");
  Serial.print(processedGyroY);
  Serial.print(", Z: ");
  Serial.print(processedGyroZ);
  Serial.println(" rad/s");
  ***/

	Serial.println("");
  
  //Serial.print("time taken for this loop");
  //Serial.println(micros() - prevTime);
  //prevTime = micros();

  //Serial.print("test ");
  //Serial.println(test);
  
  //printing time + copying accel & gyro value + correcting bias takes roughly
  //3300 microseconds
  //limit is 20000 microseconds for 50Hz
  /***
  if(micros() - prevTime > sampleDuration + 100){
    while(true){
        Serial.print("GG");
    }
  }
  //Serial.print("time taken for this loop");
  //Serial.println(micros() - prevTime);

  //keep loopo at 50Hz if it runs too fast
  while(micros() - prevTime < sampleDuration);

  prevTime = micros();
  *///  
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
