# PID Line-Following Robot

Arduino firmware for a differential-drive robot that follows a marked line by adjusting the speed of its two motors.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete PID Line-Following Robot guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/pid-line-following-robot/).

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

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| Arduino-compatible controller | Reads track sensors and computes PID steering | The sketch does not identify the physical board revision. |
| Five digital line sensors | Observe track position across the chassis | Individual left/center/right input pins. Exact sensor module is undocumented. |
| Two DC drive motors and driver | Provide differential steering | Separate PWM and direction signals for both sides. Driver model is undocumented. |
| SSD1306 OLED | Displays route selection and progress | 128 × 64 over default I²C bus, address 0x3C. |
| Three push buttons | Select the route and menu actions | Internal pull-ups in the sketch. |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino sketch labels | Right motor forward | D6 | Direction signal. |
| Arduino sketch labels | Right motor reverse | D4 | Direction signal. |
| Arduino sketch labels | Left motor forward | D3 | Direction signal. |
| Arduino sketch labels | Left motor reverse | D2 | Direction signal. |
| Arduino sketch labels | Right motor PWM | D9 | Speed command. |
| Arduino sketch labels | Left motor PWM | D10 | Speed command. |
| Arduino sketch labels | Left outer sensor | D8 | Input. |
| Arduino sketch labels | Left inner sensor | D5 | Input. |
| Arduino sketch labels | Center sensor | D11 | Input. |
| Arduino sketch labels | Right inner sensor | D12 | Input. |
| Arduino sketch labels | Right outer sensor | A0 | Analog-labeled header used as digital input. |
| Arduino sketch labels | Up button | D7 | Uses INPUT_PULLUP. |
| Arduino sketch labels | Select button | A2 | Analog-labeled header used as digital input with pull-up. |
| Arduino sketch labels | Down button | A3 | Analog-labeled header used as digital input with pull-up. |

## Setup and verification

1. Open the bundled Arduino sketch with its three companion tabs. Install the Adafruit GFX and Adafruit SSD1306 libraries used by the main tab.
2. Confirm GPIO numbering for the board in use. Test each sensor and the route-selection buttons with the motor drive disconnected.
3. Verify left and right motor commands with the chassis supported, then test the steering response and route selection on a marked track.

## Configuration notes

- Pin reference: Main_Tab.ino.ino, SHA-256 prefix 77a1f1177152. The physical Arduino model is not identified by this sketch.
- The SSD1306 display uses the selected board’s default Wire bus at I²C address 0x3C. The sketch does not override the I²C pin numbers.

## Source files

- [source/firmware/line_follower_robot/Motors.ino](source/firmware/line_follower_robot/Motors.ino)
- [source/firmware/line_follower_robot/Routing.ino](source/firmware/line_follower_robot/Routing.ino)
- [source/firmware/line_follower_robot/Sensors_PID.ino](source/firmware/line_follower_robot/Sensors_PID.ino)
- [source/firmware/line_follower_robot/line_follower_robot.ino](source/firmware/line_follower_robot/line_follower_robot.ino)

## Release notes

- Hardware details follow Main_Tab.ino.ino and its companion Arduino tabs.

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
