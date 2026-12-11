#include <Arduino.h>
#include <WiFi.h>
#include <WiFiType.h>
#include <Network.h>
#include <NetworkEvents.h>
#include <WiFiClientSecure.h>
// Import Secrets
#include "secrets.h"
// register wifi connection getting ip6
void onWiFiEvent(decltype(ARDUINO_EVENT_WIFI_STA_GOT_IP6) event) {
  if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP6) {
     WiFi.enableIPv6();
    
  }
}
WiFiClientSecure client;

// begin wifi connection
void setup_wifi(){
  WiFi.onEvent(onWiFiEvent);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("\nGlobal IPv6 Assigned: ");
    Serial.println(WiFi.globalIPv6());

  while (WiFi.status() != WL_CONNECTED){
    delay(500);
  }
  if (wssUrl != "") {

    client.setInsecure(); 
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

