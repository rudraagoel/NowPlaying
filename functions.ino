#include <ArduinoSlack.h>

ArduinoSlack slack(client, SLACK_ACCESS_TOKEN);

void updateSlackStatus(String songName, string ArtistName, int duration){
    slack.setCustomStatus(f"Listenting to" + songName + "by" + ArtistName,":musical_note:", duration);
    Serial.println("Slack Status Updated");
    

}

void clearSlackStatus(){
    slack.setCustomStatus("", "", 0);

}
