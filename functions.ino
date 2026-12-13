#include <ArduinoSlack.h>
// Slack API - Update & Clear Status
ArduinoSlack slack(client, SLACK_ACCESS_TOKEN);

void updateSlackStatus(String songName, String ArtistName, int remainingSeconds) {
    time_t now;
    time(&now); // Get current Unix timestamp in seconds

    // Calculate exact Unix timestamp when the song ends (0 = don't expire if NTP hasn't synced yet)
    String status = "Listening to " + songName + " by " + ArtistName;
    
    slack.setCustomStatus(status.c_str(), ":musical_note:", remainingSeconds);

    Serial.println("Slack Status Updated");
    Serial.println(remainingSeconds);

}

void clearSlackStatus(){
    slack.setCustomStatus("", "", 0);

}


// Fetch Spotify State & Update Status


// Spotify Webhook Calls
    // Playback Started
    
    // Playback Stopped

    // Song Updated

    // Playback Status Mgr



