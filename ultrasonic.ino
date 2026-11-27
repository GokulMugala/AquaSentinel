#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include "secrets.h"

// Hardware pins (NodeMCU ESP8266 board labels)
constexpr uint8_t TRIG_PIN = D1;
constexpr uint8_t ECHO_PIN = D2;

// HC-SR04 measurement timeout: 30 ms is approximately 5 m round-trip range.
constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;

// ThingSpeak free-channel updates must respect the service's current rate limits.
// 20 seconds is a conservative interval for a typical free channel.
constexpr unsigned long UPLOAD_INTERVAL_MS = 20000UL;

WiFiClient client;
unsigned long lastUploadMs = 0;

bool connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  Serial.print(F("Connecting to Wi-Fi"));
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long startMs = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - startMs < 20000UL) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(F("Connected. IP address: "));
    Serial.println(WiFi.localIP());
    return true;
  }

  Serial.println(F("Wi-Fi connection failed; will retry."));
  return false;
}

bool readDistanceCm(float &distanceCm) {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long durationUs =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (durationUs == 0) {
    return false; // No echo received before timeout.
  }

  distanceCm = (durationUs * 0.0343f) / 2.0f;
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  ThingSpeak.begin(client);
  connectToWiFi();
}

void loop() {
  if (!connectToWiFi()) {
    delay(2000);
    return;
  }

  float distanceCm = 0.0f;
  if (!readDistanceCm(distanceCm)) {
    Serial.println(F("No ultrasonic echo received; reading skipped."));
    delay(500);
    return;
  }

  Serial.print(F("Sensor-to-water distance: "));
  Serial.print(distanceCm, 1);
  Serial.println(F(" cm"));

  const unsigned long now = millis();
  if (now - lastUploadMs >= UPLOAD_INTERVAL_MS) {
    ThingSpeak.setField(1, distanceCm);
    const int responseCode =
        ThingSpeak.writeFields(THINGSPEAK_CHANNEL_ID,
                               THINGSPEAK_WRITE_API_KEY);

    if (responseCode == 200) {
      Serial.println(F("ThingSpeak update successful."));
    } else {
      Serial.print(F("ThingSpeak update failed. HTTP code: "));
      Serial.println(responseCode);
    }

    lastUploadMs = now;
  }

  delay(500);
}
