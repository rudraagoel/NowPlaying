#include <Arduino.h>
#include <WiFi.h>
#include <WiFiType.h>
#include <Network.h>
#include <NetworkEvents.h>

// Import Secrets
#include "secrets.h"
// register wifi connection getting ip6
void onWiFiEvent(decltype(ARDUINO_EVENT_WIFI_STA_GOT_IP6) event) {
  if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP6) {
    Serial.print("\nGlobal IPv6 Assigned: ");
    Serial.println(WiFi.globalIPv6());
  }
}
// begin wifi connection
void setup_wifi(){
  WiFi.onEvent(onWiFiEvent);
  WiFi.enableIPv6();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED){
    delay(500);
  }
  Serial.print("Local IPv4 address: ");
  Serial.println( WiFi.localIP());
}

void loop_printIP(){
  delay(1000);
  printAllIP();

}

void printIPV4(){
  Serial.print("Local IPv4 address: ");
  Serial.println( WiFi.localIP());
}

void printIPV6Global(){
  Serial.print("Global IPv6 Address:");
  Serial.println(WiFi.globalIPv6());
}

void printAllIP(){
  printIPV4();
  printIPV6Global();
}

