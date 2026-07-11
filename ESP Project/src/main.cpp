#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
const int ledPin = 2;

const char * SSID = "ANITAB LAB";
const char * PASSWORD = "Akirachix@2011";


String page(){
  return R"rawliteral(
    <!DOCTYPE html>
    <html lang='en'>
    <head>
      <title>IOT Webpage</title>
      <style>
        body { text-align: center; margin-top: 50px; }
        .btn { color: white; padding: 15px 32px; font-size: 13px; text-decoration: none; border-radius: 4px; display: inline-block; margin: 10px; }
        .on { background-color: #000000; }
        .off { background-color: #B32A85; }
      </style>
    </head>
    <body>
      <h1>Blog by Lovely People</h1>
      <p>Nuru is made up of lovely and sweet people. They are simply awesome.</p>

      <p>
        <a href='/led/on' class='btn on'>Turn LED ON</a>
        <a href='/led/off' class='btn off'>Turn LED OFF</a>
      </p>
    </body>
    </html>
  )rawliteral";
}

void handleRoot(){
  server.send(200, "text/html", page());
}


void handleLedOn(){
  digitalWrite(ledPin, HIGH);


  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLedOff(){
  digitalWrite(ledPin, LOW);


  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  server.begin();

  Serial.println("\nConnected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient();
}