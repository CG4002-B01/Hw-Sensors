# Hardware Sensors
This repository contains codes for the Hardware Sensors. 

# Folders
## Glove
The [glove](glove) folder contains Arduino code for the gun. When uploading the code onto the beetle,
ensure that the IMU's bias values belongs to the correct set of hardware. For example, the IMU bias 
values for the glove of player 1 should be uploaded onto player 1's glove and not onto player 2's 
glove.

## Gun
The [gun](gun) folder contains Arduino code for the gun. When uploading the code onto the beetle,
ensure that the address of the IR Transmitter belongs to the correct set of hardware. For example,
player 1 gun should transmit the address of player 1 and so on.

## Vest
The [vest](vest) folder contains Arduino code for the vest. When uploading the code onto the beetle,
ensure that the address of the IR Transmitter belongs to a different player than the player of the
current vest. For example, for player 1 vest, it should only accept the IR transmitter address from
player 2 and vice versa.

# Libraries used
## IR Transmitter and Receiver
The IR Transmitter and Receiver requires the use of the [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote) library.

## IMU
The IMU makes use of the [Adafruit MPU6050](https://github.com/adafruit/Adafruit_MPU6050) library. 

## LED strip
The LED strip makes use of the [FastLED](https://github.com/FastLED/FastLED) library.

# Schematic for the hardware
## Glove
![glove schematic](assets/glove.png)

## Gun
![gun schematic](assets/gun.png)

## Vest
![vest schematic](assets/vest.png)
