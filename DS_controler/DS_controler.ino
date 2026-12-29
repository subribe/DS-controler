#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <esp_task_wdt.h>
#include <esp_partition.h>
#include <esp_random.h>
#include <esp_arduino_version.h>
#if !defined(CONFIG_IDF_TARGET_ESP32C3) || ESP_ARDUINO_VERSION_MAJOR < 3
#error Select ESP32C3 Dev Module with Arduino-ESP32 3.x
#endif
#include <OneWire.h>
#include <ArduinoJson.h>
#include <mqtt_client.h>
#include <Preferences.h>
#include <time.h>
#include <esp_system.h>
#include "controller.h"

void setup(){startController();}
void loop(){tickController();}
