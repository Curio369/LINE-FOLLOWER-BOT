# Line Follower Bot Project

## What I Made
A simple line follower robot using Arduino and 5 IR sensors. It follows a black line on white surface.

## Components Used
- Arduino Uno
- 5x IR sensors (TCRT5000)
- L298N motor driver
- 2 DC motors with wheels
- Chasis and wires

## How It Works

The bot reads 5 sensors and decides what to do:
- Center sensor sees line → go straight
- Left sensors see line → turn left  
- Right sensors see line → turn right
- No sensors see line → search for it

For turning I just change motor speeds. Slower left motor = turn left, slower right motor = turn right.

## The Code

Pretty straightforward:
1. `readSensors()` - reads all 5 sensors
2. `decide()` - checks sensor pattern and calls appropriate function
3. Motor functions - `forward()`, `slightLeft()`, `hardLeft()`, etc.

Used `digitalWrite()` for motor direction (forward/backward) and `analogWrite()` for speed control (0-255).

## What I Learned

- How IR sensors detect black vs white (reflection)
- Motor control with H-bridge (IN1/IN2 for direction, PWM for speed)
- Difference between `digitalWrite()` and `analogWrite()`

## What Could Be Better

1. Add PID control for smoother movement (right now its bit jerky)
2. Handle more sensor patterns


**Date**: 23 Oct 2025  
**By**: KARTIKEY GUPTA  
