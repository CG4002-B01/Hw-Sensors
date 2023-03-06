import serial
import time

# Strucutre of data directory
    # Data dir
        # User1 dir
            # 30 grenade csv files
            # 30 shield csv files
            # 30 reload csv files
            # 30 final csv files
            # 30 idle csv files
        # User2 dir
            # ...
        # User3 dir
            # ...
        # User4 dir
            # ...
        # User5 dir
            # ...

# How this script works
    # One person will do 20 grenade actions, 20 sheild, 20 reload, 20 final, 20 idle actions continuously

# Go to Arduino IDE to see which COM is being used
ser = serial.Serial('COM4', 115200)


ser.flushInput() # Clear the queue so data does not overlap and create erroneous data points

# Settings
file_number = 0
user = 4
action = 'grenade'
#action = 'shield'
#action = 'reload'
#action = 'final'
#action = 'idle'

# Wait 5 seconds
t_end = time.time() + 5
print("Wait for 5 secs before reading data")
while time.time() < t_end:
    continue

# Collect data
while True:
    # Step 1: Open file
    f1 = open('dataset6Mar/user' + str(user) +'/' + action + str(file_number) + ".csv", "w")
    ser.flushInput()
    ser.flushOutput()
    # Step 2: Inform user
    print("Start " + action + " for file " + str(file_number))

    while True:
        try:
            ser_bytes = ser.readline()
            #print(ser_bytes)
            decoded_bytes = (ser_bytes.decode("utf-8")).rstrip('\n')
            #print(decoded_bytes)
            f1.write(decoded_bytes)
        except:
            print("Stop taking data")
            break
    
    
    # Stall for a while so user can reset hand to rest position
    print("Put down hand to reset")
    t_end = time.time() + 3
    while time.time() < t_end:
        continue

    file_number += 1
