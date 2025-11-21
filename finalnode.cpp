 #include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <WiFi.h>
#include <esp_now.h>

#define LED_PIN 2
#define BUZZER_PIN 4

// Change this to your Gateway MAC
uint8_t gatewayMac[] = {0x88, 0x57, 0x21, 0x6F, 0xB3, 0x58};

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890AB"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-BA0987654321"

void localAlert() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(400);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

// *************** FIXED CALLBACK ***************
void onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  if (info->tx_status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("ESP-NOW SEND OK");
  } else {
    Serial.println("ESP-NOW SEND FAILED");
  }
}
// **********************************************

class CallbackHandler : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *characteristic) {
    String rxValue = characteristic->getValue();

    Serial.print("BLE wrote: ");
    Serial.println(rxValue);

    if (rxValue == "SOS") {
      localAlert();

      const char *msg = "SOS ALERT";
      esp_now_send(gatewayMac, (uint8_t*)msg, strlen(msg));
    }
  }
};

void setupBLE() {
  BLEDevice::init("NodeA_ESP32");
  BLEServer *server = BLEDevice::createServer();
  BLEService *service = server->createService(SERVICE_UUID);

  BLECharacteristic *characteristic = service->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_WRITE
  );

  characteristic->setCallbacks(new CallbackHandler());
  characteristic->setValue("READY");

  service->start();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->start();

  Serial.println("BLE advertising as NodeA_ESP32");
}

void setupEspNow() {
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init FAILED!");
    return;
  }

  esp_now_register_send_cb(onDataSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, gatewayMac, 6);
  peer.channel = 1;
  peer.encrypt = false;

  if (esp_now_add_peer(&peer) == ESP_OK)
    Serial.println("ESP-NOW peer added");
  else
    Serial.println("ESP-NOW peer add FAILED");
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  setupBLE();
  setupEspNow();

  Serial.println("Node Ready");
}

void loop() {}