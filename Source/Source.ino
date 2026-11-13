#include <ArduinoJson-v7.4.3.h>
#include <WebServer.h>
#include <WiFi.h>

const char *apSsid = "Capstone Group B3 - SweatBioSensor";
const char *apPassword = "Sweat123";

// Apparently, pin 2 is connected to wifi. That's why it wasn't reading
// anything.
// https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html
const int potentiometerPin = 35; // Pin connected to the potentiometer
const int ledPin = 25;           // Pin connected to the LEDv

WebServer server(80);

bool ledEnabled = false;
int potValue = 0;
int ledIntensity = 0;

const char page[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta charset="utf-8">
  <title>Sweat BioSensor</title>
</head>
<body>
  <main>
    <h1>Sweat BioSensor</h1>
    <label><input id="enabled" type="checkbox"> Enable LED</label>
    <p>Potentiometer: <span class="value" id="pot">--</span> / 4095</p>
    <progress id="level" max="255" value="0"></progress>
    <p>LED intensity: <span class="value" id="brightness">--</span> / 255</p>
  </main>
  <script>
    const enabled = document.getElementById('enabled');
    let updating = false;
    enabled.addEventListener('change', async () => {
      updating = true;
      try {
        await fetch('/led?enabled=' + (enabled.checked ? '1' : '0'));
      } catch (error) {
        console.error(error);
      }
      updating = false;
    });
    async function refresh() {
      try {
        const state = await (await fetch('/state')).json();
        if (!updating) enabled.checked = state.enabled;
        document.getElementById('pot').textContent = state.pot;
        document.getElementById('brightness').textContent = state.brightness;
        document.getElementById('level').value = state.brightness;
      } catch (error) {
        console.error(error);
      }
    }
    refresh();
    setInterval(refresh, 500);
  </script>
</body>
</html>
)HTML";

void handleState();
void handleLed();

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32-S2!");

  // Set the LED pin as an output
  pinMode(ledPin, OUTPUT);
  pinMode(potentiometerPin, INPUT);

  // Start a direct-access network as well as trying the configured Wi-Fi.
  // This lets clients reach the ESP32 even if the Wi-Fi blocks device-to-device
  // traffic.
  WiFi.mode(WIFI_AP_STA);
  if (WiFi.softAP(apSsid, apPassword)) {
    Serial.print("Device access point: ");
    Serial.println(apSsid);
    Serial.print("Connect to it, then open http://");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Failed to start the device access point");
  }

  // Setup the server routing
  // Remember when we used to do this in laravel then vue?
  // Damn, the good old days
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", page); });
  server.on("/state", HTTP_GET, handleState);
  server.on("/led", HTTP_GET, handleLed);
  server.onNotFound([]() {
    server.send(404, "text/plain",
                "Not found. Open the ESP32 address shown in Serial Monitor.");
  });
  server.begin();

  // Tell the user everything works
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  // Read the analog input from the potentiometer
  potValue = analogRead(potentiometerPin);

  // Map the potentiometer values to LED intensity levels, if LED is enabled
  // Otherwise, set it to 0
  ledIntensity = ledEnabled ? map(potValue, 0, 4095, 0, 255) : 0;

  // Control the LED intensity using analogWrite
  analogWrite(ledPin, ledIntensity);

  // Print potentiometer values and LED intensity to Serial Monitor
  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print(" | LED Intensity: ");
  Serial.println(ledIntensity);

  delay(100); // Add a small delay to avoid flickering in the Serial Monitor
}

void handleState() {
  JsonDocument doc;

  // Make the JSON
  doc["enabled"] = ledEnabled;
  doc["pot"] = potValue;
  doc["brightness"] = ledIntensity;

  // Then convert it to the payload
  String payload;
  serializeJson(doc, payload);

  // Now send this over to whoever requested it
  server.send(200, "application/json", payload);
}

void handleLed() {
  if (server.hasArg("enabled")) {
    // Basically, if the args has a value of "1", then it is enabled
    // Yea yea js is funky like that with string <-> int
    ledEnabled = server.arg("enabled") == "1";
  }

  // Okay, not sure if this is necessary, but doing it anyway...
  // It's not like the html code read this or anything :shrug:
  server.send(200, "text/plain", ledEnabled ? "LED Enabled" : "LED Disabled");
}
