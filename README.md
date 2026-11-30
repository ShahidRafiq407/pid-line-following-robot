# PID Line-Following Robot

Arduino firmware for a differential-drive robot that follows a marked line by adjusting the speed of its two motors.

**Stage** · Firmware implemented

## System overview

```mermaid
flowchart TD
    n0["Line sensor readings"] --> n1["Estimate line position"]
    n1["Estimate line position"] --> n2["PID steering correction"]
    n2["PID steering correction"] --> n3["PWM motor commands"]
    n3["PWM motor commands"] --> n4["Differential drive"]
```

## Project notes

- The firmware separates sensor processing, PID correction, motor control, and route logic.
- PWM motor commands allow the robot to correct its heading as the line moves away from the center of the sensor array.
