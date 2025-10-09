#include <Arduino.h>
#include <MyLD2410.h>

HardwareSerial sensorSerial(1);
MyLD2410 radar(sensorSerial, true);  // Enable debug

void setup() {
  Serial.begin(115200);
  sensorSerial.begin(256000, SERIAL_8N1, 20, 21);  // RX=20, TX=21

  if (radar.begin()) {
    Serial.println("Sensor online!");
    radar.enhancedMode(true);  // Optional: enable enhanced mode
  } else {
    Serial.println("Sensor not responding.");
  }
}

void loop() {
  auto result = radar.check();

  if (result == MyLD2410::DATA) {
    if (radar.presenceDetected()) {
      Serial.println("Presence detected!");
      Serial.print("Distance: ");
      Serial.println(radar.detectedDistance());
    } else {
      Serial.println("No presence.");
    }
  }

  delay(500);
}
