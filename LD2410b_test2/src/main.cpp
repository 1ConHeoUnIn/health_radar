#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <MyLD2410.h>

HardwareSerial sensorSerial(1);
MyLD2410 radar(sensorSerial, true);  // Enable debug
const char* ssid = "Busan";
const char* password = "918340030";
const char* mqtt_server = "df5deb281fad4d268075341ceb1df15f.s1.eu.hivemq.cloud";

const int mqtt_port = 8883;
const char* mqtt_topic = "home/sensor";

//MQTT client
WiFiClientSecure secureClient;
PubSubClient client(secureClient);

void setup_wifi() {
  delay(10);
  Serial.println("Kết nối WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nĐã kết nối WiFi!");
}

const char* mqtt_user = "ld2410b";     // Thay bằng username MQTT thật
const char* mqtt_pass = "1Conheounin";     // Thay bằng password MQTT thật

void reconnect() {
  while (!client.connected()) {
    Serial.print("Đang kết nối MQTT...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
      Serial.println("Thành công!");
    } else {
      Serial.print("Thất bại, mã lỗi: ");
      Serial.println(client.state());
      delay(5000);
    }
  }
}


void setup() {
  Serial.begin(115200);
    setup_wifi();

  secureClient.setInsecure(); // Bỏ qua xác thực chứng chỉ
  client.setServer(mqtt_server, mqtt_port);
  sensorSerial.begin(256000, SERIAL_8N1, 20, 21);  // RX=20, TX=21

  if (radar.begin()) {
    Serial.println("Sensor online!");
    radar.enhancedMode(true);  // Optional: enable enhanced mode
  } else {
    Serial.println("Sensor not responding.");
  }
}

void loop() {
   if (!client.connected()) {
    reconnect();
  }
  client.loop();
  auto result = radar.check();

  if (result == MyLD2410::DATA) {
    if (radar.presenceDetected()) {
      Serial.println("Presence detected!");
      Serial.print("Distance: ");
      Serial.println(radar.detectedDistance());
      String payload = String(radar.detectedDistance());
      client.publish(mqtt_topic, payload.c_str());
     
    } else {
      Serial.println("No presence.");
      client.publish(mqtt_topic, "No presence.");
    }
  }

  delay(500);
}
