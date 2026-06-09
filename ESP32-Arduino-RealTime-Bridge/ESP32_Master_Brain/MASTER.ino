#include <Wire.h>

// PID Variables
double setpoint = 0;   // Target speed/position
double input = 0;      // Current encoder reading
double output = 0;     // PWM value
double kp = 1.5, ki = 0.1, kd = 0.05;
double error, lastError, integral;

unsigned long lastTime;
const int sampleTime = 10; // 10ms PID loop interval

void setup() {
  Wire.begin(8);
  Wire.onReceive(receiveEvent);
  pinMode(9, OUTPUT); // Motor PWM Pin
}

void loop() {
  unsigned long now = millis();
  if (now - lastTime >= sampleTime) {
    // 1. Read Encoder (Simulated here)
    input = analogRead(A0); 
    
    // 2. PID Calculation
    error = setpoint - input;
    integral += error * sampleTime;
    double derivative = (error - lastError) / sampleTime;
    output = (kp * error) + (ki * integral) + (kd * derivative);
    
    // 3. Output to Motor
    analogWrite(9, constrain(output, 0, 255));
    
    lastError = error;
    lastTime = now;
  }
}

void receiveEvent(int howMany) {
  if (Wire.available() >= 2) {
    // Read 2 bytes and combine them into an int (0-1023)
    int val = Wire.read() << 8 | Wire.read();
    setpoint = val;
  }
}