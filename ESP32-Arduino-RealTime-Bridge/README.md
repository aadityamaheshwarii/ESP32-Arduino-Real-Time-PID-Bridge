# ESP32-Arduino Real-Time PID Bridge

A robust "Master-Slave" architecture designed to solve PID jitter in robotics. 

## The Problem
When running PID loops directly on an ESP32, Wi-Fi and Bluetooth background tasks can cause intermittent latency ("jitter"). This ruins the timing accuracy required for stable motor control and PID stability.

## The Solution
This project uses the **ESP32 as a "Brain"** (handling Cloud/Web/MQTT tasks) and an **Arduino Uno as a "Real-Time Co-Processor"** (handling high-frequency PID loops and motor PWM).

### Architecture Overview
* **ESP32 (Master):** Manages network connectivity and sends `setpoint` commands via I2C.
* **Arduino (Slave):** Performs fixed-interval (10ms) PID calculations and hardware control, isolated from network interrupts.



### Hardware Connections
| ESP32 | Arduino Uno |
| :--- | :--- |
| GPIO 21 (SDA) | A4 |
| GPIO 22 (SCL) | A5 |
| GND | GND |

*Note: Use a Logic Level Converter (3.3V to 5V) for the I2C lines to ensure signal integrity.*

### Communication Protocol
Data is transferred as 2-byte packets to represent integer setpoints (0–65535). 
* **Master:** Sends `(newTarget >> 8) & 0xFF` followed by `newTarget & 0xFF`.
* **Slave:** Reconstructs the integer using `Wire.read() << 8 | Wire.read()`.

## License
This project is open-source under the MIT License.