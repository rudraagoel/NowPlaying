
#include <ArduinoSlack.h>
#include <ArduinoJson.h>
#include <time.h>

ArduinoSlack slack(client, SLACK_ACCESS_TOKEN);

String lastTrackId = "";
bool slackStatusActive = false;

unsigned long lastSpotifyCheck = 0;

const unsigned long SPOTIFY_POLL_INTERVAL = 7000;


void updateSlackStatus(String songName, String artistName, int remainingSeconds) {

    String status = "Listening to " + songName + " by " + artistName;

    slack.setCustomStatus(
        status.c_str(),
        ":musical_note:",
        remainingSeconds
    );

    slackStatusActive = true;

    Serial.println("[Slack] Status updated: " + status);
    Serial.println("[Slack] Expires in: " + String(remainingSeconds) + " seconds");
}


void clearSlackStatus() {

    if (!slackStatusActive) return;

    slack.setCustomStatus("", "", 0);

    slackStatusActive = false;
    lastTrackId = "";

    Serial.println("[Slack] Status cleared");
}


void onPlaybackStopped() {

    if (slackStatusActive) {
        clearSlackStatus();
    }

    lastTrackId = "";

    Serial.println("[Spotify] Playback stopped or paused");
}


void onSongChanged(
    String trackId,
    String songName,
    String artistName,
    int remainingSeconds
) {

    if (trackId == lastTrackId) return;

    Serial.println("[Spotify] New track detected!");
    Serial.println("Track: " + songName);
    Serial.println("Artist: " + artistName);

    updateSlackStatus(songName, artistName, remainingSeconds);

    lastTrackId = trackId;
}


void managePlayback() {

    if (millis() - lastSpotifyCheck < SPOTIFY_POLL_INTERVAL) {
        return;
    }

    lastSpotifyCheck = millis();

    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    JsonDocument filter;

    filter["is_playing"] = true;
    filter["progress_ms"] = true;

    filter["item"]["id"] = true;
    filter["item"]["name"] = true;
    filter["item"]["duration_ms"] = true;
filter["item"]["artists"] = true;
    response res = sp.get_currently_playing_track(filter);

    // No active playback
    if (res.status_code == 204) {
        onPlaybackStopped();
        return;
    }

    if (res.status_code != 200) {

        Serial.println(
            "[Spotify] API error: " + String(res.status_code)
        );

        return;
    }

    bool playing = res.reply["is_playing"] | false;

    if (!playing) {
        onPlaybackStopped();
        return;
    }

    String trackId = res.reply["item"]["id"] | "";
    String songName = res.reply["item"]["name"] | "";

    long duration = res.reply["item"]["duration_ms"] | 0L;
    long progress = res.reply["progress_ms"] | 0L;

    String artistName = "";

    JsonArrayConst artists =
        res.reply["item"]["artists"].as<JsonArrayConst>();

    for (JsonObjectConst artist : artists) {

        String name = artist["name"] | "";

        if (name.length() == 0) continue;

        if (artistName.length() > 0) {
            artistName += ", ";
        }

        artistName += name;
    }

    if (songName.length() == 0 || artistName.length() == 0) {
        return;
    }

    if (trackId.length() == 0) {
        trackId = songName + "|" + artistName;
    }

    long remainingMs = duration - progress;

    if (remainingMs < 0) remainingMs = 0;

    int remainingSeconds = (remainingMs + 999) / 1000;

    if (trackId != lastTrackId) {

        onSongChanged(
            trackId,
            songName,
            artistName,
            remainingSeconds
        );

    }
}
