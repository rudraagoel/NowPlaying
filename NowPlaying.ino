String wssUrl = getSocketUrl();

void setup(){
    Serial.begin(115200);
    setup_wifi();
    printAllIP();

    wsClient.onMessage(onMessage);
    wsClient.connect(wssUrl);
}
void loop(){
  updateSlackStatus("Hello World", "Artist", 10000);
    // WebHook for Slack Status being Cleared. 
  if (wsClient.available()) {
    wsClient.poll();
  } else {
    delay(3000);
    if (wssUrl != "") wsClient.connect(wssUrl);
  }
    
}