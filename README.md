# SumoBot

An autonomous sumo robot built on the ATmega328P microcontroller with 
a custom PCB and sensor-driven motor control.

![SumoRobot](Images/SumoRobot4.JPG)
![SumoRobot](Images/SumoRobot2.JPG)

## What it does
- Autonomous operation using onboard IR and proximity sensors
- DC motor control via PWM for precise movement and straight trajectory
- Sensor thresholding tuned to improve engagement success by ~20%
- Custom PCB designed, soldered, and debugged from scratch

## Hardware
- ATmega328P microcontroller
- SN754410 H-bridge motor driver
- HCSR04 ultrasonic sensors
- SG90 servo motor
- 16MHz crystal clock
- LM7805 voltage regulators
- 2x DC motors
- Custom PCB — designed, soldered, and debugged from scratch

![PCB](Images/PCB1.png)
![PCB](Images/PCB2.png)

## Stack
- Firmware: C++ (Arduino IDE)
- Microcontroller: ATmega328P
- Motor Driver: L298N
- Communication: PWM