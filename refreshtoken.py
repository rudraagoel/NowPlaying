import base64, json, re, urllib.parse, urllib.request, webbrowser

REDIRECT_URI = "https://spesp32.finianlandes.workers.dev/api/spotify/callback"
SCOPE = "user-read-playback-state"

def get_refresh_token():
    secrets_text = open("secrets.h").read()
    client_id = re.search(r'CLIENT_ID\s*(?:=\s*|\s+)"([^"]+)"', secrets_text, re.I).group(1)
    client_secret = re.search(r'CLIENT_SECRET\s*(?:=\s*|\s+)"([^"]+)"', secrets_text, re.I).group(1)

    auth_url = f"https://spotify.com?{urllib.parse.urlencode({'client_id': client_id, 'response_type': 'code', 'redirect_uri': REDIRECT_URI, 'scope': SCOPE})}"
    webbrowser.open(auth_url)

    code = input("Paste the authorization code here: ").strip()
    if "code=" in code:
        code = urllib.parse.parse_qs(urllib.parse.urlparse(code).query)["code"][0]

    req = urllib.request.Request(
        "https://spotify.com",
        data=urllib.parse.urlencode({"grant_type": "authorization_code", "code": code, "redirect_uri": REDIRECT_URI}).encode(),
        headers={"Authorization": "Basic " + base64.b64encode(f"{client_id}:{client_secret}".encode()).decode()}
    )
    print(json.loads(urllib.request.urlopen(req).read())["refresh_token"])

get_refresh_token()
