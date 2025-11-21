#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

#define LEDPIN 2
#define BUZZER_PIN 15

void onDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
  Serial.print("Received: ");
  String msg = "";
  for (int i = 0; i < len; i++) msg += (char)data[i];
  Serial.println(msg);

  if (msg == "SOS_RECEIVED") {

    digitalWrite(LEDPIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(3000);
    digitalWrite(LEDPIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println("Alarm Triggered!");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LEDPIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("Gateway ESP32 Started");
  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());   // VERY IMPORTANT — copy this

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(onDataRecv);
}

void loop() {}