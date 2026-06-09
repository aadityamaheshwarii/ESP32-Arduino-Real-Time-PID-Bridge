#include <Wire.h>

void setup() {
  Wire.begin(); 
}

void loop() {
  // ESP32 is busy with WiFi...
  // Example: Receive command from Cloud
  int newTarget = 500; // Example target from MQTT/HTTP
  
  // Send to Arduino
  Wire.beginTransmission(8);
  Wire.write((newTarget >> 8) & 0xFF); // High byte
  Wire.write(newTarget & 0xFF);        // Low byte
  Wire.endTransmission();
  
  delay(5000); // Only update periodically or upon command
}