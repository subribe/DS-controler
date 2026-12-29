#include "config.h"
#include "gpio.h"
#include "broker.h"
#include "network.h"
#include "actions.h"
#include "options.h"
#include "web.h"
#include "routes.h"
void startWatchdog(){
  esp_task_wdt_config_t wdt={};
  wdt.timeout_ms=15000;
  wdt.idle_core_mask=1; // ESP32-C3 has one core
  wdt.trigger_panic=true;
  esp_err_t rc=esp_task_wdt_reconfigure(&wdt);
  if(rc==ESP_ERR_INVALID_STATE)rc=esp_task_wdt_init(&wdt);
  if(rc==ESP_OK){
    watchdogReady=esp_task_wdt_status(nullptr)==ESP_OK || esp_task_wdt_add(nullptr)==ESP_OK;
  }
  if(!watchdogReady)Serial.println("Nie udalo sie uruchomic watchdog");
}
void startController(){
 Serial.begin(115200);pinMode(KEY_PIN,INPUT_PULLUP);pinMode(LED_PIN,OUTPUT);digitalWrite(LED_PIN,HIGH);
 nv.begin("dsc",false);loadSettings();
 if(!validatePins(cfg)){defaults(cfg);fsOK=false;}
 cmds=xQueueCreate(12,sizeof(Command));initIO();
 WiFi.persistent(false);WiFi.setHostname(cfg.host);WiFi.mode(WIFI_STA);
 identity="ds_"+WiFi.macAddress();identity.replace(":","");identity.toLowerCase();
 token=String(esp_random(),HEX)+String(esp_random(),HEX)+String(esp_random(),HEX);
 WiFi.setAutoReconnect(false);if(cfg.ssid[0])connectWiFi(false);else hotspot();
 routes();web.begin();lastCycle=millis();startWatchdog();
}
void tickController(){
 static uint32_t last=0;uint32_t now=millis();uptimeMs+=now-last;last=now;
 if(watchdogReady)esp_task_wdt_reset();
 if(rebootAt){
  silenceOutputs();
  if(int32_t(now-rebootAt)>=0){disconnectBroker();ESP.restart();}
  delay(2);return;
 }
 if(pendingIP&&now-ipStart>90000){rebootSoon();return;}
 button();if(rebootAt)return;network();updateLED();tickIO(connectedMQ&&linked);sensors();brokerLoop();web.handleClient();delay(1);
}
