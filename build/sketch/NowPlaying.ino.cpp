#line 1 "C:\\code\\NowPlaying\\NowPlaying.ino"
#include <Arduino.h>
#include <WiFi.h>

const char *ssid = "Airtel_sama_1015";          // Change this to your WiFi SSID
const char *password = "air53905";  // Change this to your WiFi password


#line 8 "C:\\code\\NowPlaying\\NowPlaying.ino"
void setup();
#line 31 "C:\\code\\NowPlaying\\NowPlaying.ino"
void loop();
#line 8 "C:\\code\\NowPlaying\\NowPlaying.ino"
void setup() {
  Serial.begin(115200);


  Serial.println();
  Serial.println("******************************************************");
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}


void loop(){
  delay(1000);

  Serial.println("");

  Serial.println("WiFi connected");

  Serial.println("Local IPv4 address: ", WiFi.localIP());

  Serial.println("Public IPv6: ", WiFi.globalIPv6());
  
  

}

