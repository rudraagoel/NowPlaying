#include <SpotifyEsp32.h>
#include <time.h>

// Import Secrets
#include "secrets.h"
Spotify sp(SPOTIFY_CLIENT_ID, SPOTIFY_CLIENT_SECRET, REFRESH_TOKEN  );
String lastTrack ="";
void setup(){
    Serial.begin(115200);
    setup_wifi();
    printAllIP();
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");

    sp.begin();
   
}
void getRefreshToken(){
    sp.set_scopes("user-read-playback-state");
    sp.begin();
    while (!sp.is_auth()) {
        sp.handle_client();
    }
    Serial.println(sp.get_user_tokens().refresh_token);
}
long getRemainingMs() {
  JsonDocument filter;
  filter["progress_ms"] = true;
  filter["item"]["duration_ms"] = true;

  // Actual method name in SpotifyEsp32 v5.0.2:
  response res = sp.get_currently_playing_track(filter);
  if (res.status_code == 200) {
    long duration = res.reply["item"]["duration_ms"] | 0L;
    long progress = res.reply["progress_ms"] | 0L;
    return duration - progress;
  }
  return 0;
}


void loop(){
  
   if (sp.is_playing()) {
    // Helper function that returns a String:
    String track = sp.current_track_name();

    if (track != lastTrack && track != "Something went wrong") {
      lastTrack = track;
      String artist = sp.current_artist_names();
      updateSlackStatus(track, artist, getRemainingMs());

      Serial.println("Track: " + track);
      Serial.println("Artist: " + artist);
    }
  } else {
    Serial.println("Nothing playing");
  }
    
}