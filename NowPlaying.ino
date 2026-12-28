#include <SpotifyEsp32.h>
#include <time.h>
// Import Secrets
#include "secrets.h"

Spotify sp(SPOTIFY_CLIENT_ID, SPOTIFY_CLIENT_SECRET, REFRESH_TOKEN  );
String lastTrack = "";
void setup(){
    Serial.begin(115200);
    setup_wifi();
    printAllIP();
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");

    sp.begin();
   
}


void loop(){
 
    managePlayback();
    delay(100);
}

    
 