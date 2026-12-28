# Now Playing - Spotify x Slack! built by Rudra Goel

## Project Overview
### Now Playing is a tool that syncs the music you're playing on Spotify with your Slack Status!
### There's no native feature within slack that lets you sync your spotify listenting to your profile, hence instead of using other people's apps, why not host your own? 
### It runs on an ESP32, no cost Spotify and Slack API integration (Spotify Premium might be needed for API)

# Requirements
### Hardware
- ESP32 Development Board 
- USB Data Cable
- Working 2.4ghz WiFi connection connected to the ESP32!
### Software
- Arduino IDE / VS Code compatible with Arduino Dev board via Extensions to flash firmware. 
- Git / Github

### Dependencies
- SlackAPI - 1.0.1
- ArduinoJson - 7.4.3
- ArduinoWebsockets - 0.5.4
- SpotifyESP32 - 5.0.2 - https://github.com/FinianLandes/SpotifyEsp32
- ESP32 WiFi / Base Libraries

esp32 development platform & a pre-setup IDE


## Setup

## Spotify Developer App Setup
1. Create a Spotify Developer application.
2. Obtain Client ID and Client Secret.
3. Configure the Redirect URI to be "https://spesp32.finianlandes.workers.dev/api/spotify/callback"
4. Enable the following Scopes:

playlist-read-private

playlist-read-collaborative

playlist-modify

ugc-image-upload

user-follow-read

playlist-modify-private

user-read-email

user-read-private

user-modify

app-remote-control

streaming

user-follow-modify

user-modify-playback-state

user-library-read

user-library-modify

playlist-modify-public

playlist-read

user-read-playback-state

user-read-currently-playing

user-read-recently-played

user-read-playback-position

user-top-read

5. Save your application credentials, and update secrets.h


### Spotify Refresh Token
1. First, put in secrets.h the spotify client id and secret, then 
1. Run the refresh-token generation process.
2. Authorize your Spotify account.
3. Grant the requested permissions.
4. Retrieve the refresh token.
5. Save it securely in secrets.h.

Authorization is only needed once & is needed to connect and fetch details of your spotify account activity. 



### Slack App Setup
1. Create a Slack application.
2. Create using manifest in slack-bot.manifest
3. Install the app to your workspace.
4. Obtain the required user OAuth token.

## Configuration

### Setting up secrets.h
- Copy `secrets.example.h` to `secrets.h`.
- Fill in Wi-Fi credentials.
- Add Spotify Client ID and Client Secret.
- Add Spotify Refresh Token.
- Add Slack credentials.
- Keep `secrets.h` private and never commit it.


### Updating SlackAPI Library
##### Since the official keepers have not updated it to work with ArduinoJson's latest version, it is causing a glitch between API's and Slack API library, you can go to my repository at https://github.com/rudraagoel/arduino-slack-api where I've created a simple fix for it, you can simply go to where your libraries are installed, and replace the folder with the repository's contents. 
#### If you need any help, DM me on slack @rudragoel2012, or send me an email @ rudragoel2012@gmail.com
#### My fork contains a compatibility fix for ArduinoJson 7. Built on SlackAPI version 1.0.1
## Running on ESP32 & Deployment
1. Connect your ESP32.
2. Open the project in Arduino IDE.
3. Select the appropriate ESP32 board.
4. Select the correct serial port.
5. Verify your configuration.
6. Compile and upload.
7. Open Serial Monitor.
8. Verify Spotify and Slack connectivity.



## Troubleshooting
In case of any issues, kindly create an issue within the github repository, or DM me on Slack or Email, so I can fix it! 

In case of expired tokens, or spotify authorization errors, attempt to refresh the tokens and update them in secrets.h
And, make sure your scopes are correct if API calls are not working.

Rest you can ask AI if needed!


## How it works
It simply uses Spotify PlayBack monitoring and track change detection, along with the spotify api, to constantly sync them. 
It has API polling so that they don't return an error due to too many rquests, and handle Pause and Stop playback as well!