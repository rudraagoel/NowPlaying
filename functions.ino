#include <ArduinoSlack.h>
// Slack API - Update & Clear Status
ArduinoSlack slack(client, SLACK_ACCESS_TOKEN);

void updateSlackStatus(String songName, String ArtistName, int duration){
    slack.setCustomStatus("Listenting to" + songName + "by" + ArtistName,":musical_note:", duration);
    Serial.println("Slack Status Updated");
    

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



// Slack Status updated manually mgr
