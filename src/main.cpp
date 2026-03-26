#include <Arduino.h>
#include "myEspLib.h"

//#define DEBUG
#ifdef DEBUG
  #define LOG(x) if (Serial) Serial.println(x)
#else
  #define LOG(x)
#endif


#define uS_TO_S_FACTOR 1000000ULL
uint64_t time_to_sleep = 3600;  /* sleep interval in seconds */

RTC_DATA_ATTR int bootcount = 0;

/* TODO: add RTC_DATA_ATTR variables for state that must survive deep sleep */
// RTC_DATA_ATTR int previous_value = 0;

char mqtt_message[200];


void setup() {
  Serial.begin();  // CDC USB — no baud rate needed for XIAO ESP32-C3
  bootcount++;
  LOG("Waking Up — boot #" + String(bootcount));

  setCpuFrequencyMhz(80);

  /* TODO: configure pins */
  // pinMode(MY_PIN, INPUT);

  /* TODO: power up sensors if needed */
  // digitalWrite(SENSOR_POWER_PIN, HIGH);

  /* TODO: read sensors */
  // int value = analogRead(MY_PIN);

  /* TODO: power down sensors */
  // digitalWrite(SENSOR_POWER_PIN, LOW);

  /* TODO: build MQTT payload */
  // snprintf(mqtt_message, sizeof(mqtt_message),
  //   "{\"value\":%d}", value);

  /* Connect and publish */
  if (connectNetwork()) {
    if (mqttClient.connected()) {
      mqttClient.publish("esp/your/topic", mqtt_message);
    }
  }

  delay(2000);  /* allow publish to complete */
  disconnectNetwork();
  LOG("Deep sleep start");

  esp_sleep_enable_timer_wakeup(time_to_sleep * uS_TO_S_FACTOR);
  esp_deep_sleep_start();
}

void loop() {}
