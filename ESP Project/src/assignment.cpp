#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

WebServer server(80);
const int led = 2;
int blink_interval = 500;
unsigned long previous_rate = 0;
bool ledState = LOW;

String Page()
{
  String list = "";
  int result = WiFi.scanComplete();

  if (result > 0) {
    for (int i = 0; i < result; i++) {
      list += "<p>" + WiFi.SSID(i) + " (" + WiFi.RSSI(i) + " dBm)</p>";
    }
    WiFi.scanDelete();
  } else if (result == 0) {
    list = "<p>No networks found.</p>";
  } else {
    list = "<p>Scanning...</p>";
  }
  WiFi.scanNetworks(true, false);
  return "<!DOCTYPE html><html><head><title>ESP</title>"
         "<style>"
         "body{font-family:sans-serif;display:flex;justify-content:center;align-items:center;min-height:100vh;margin:0;padding:20px;color:#333;background:#fff;}"
         ".container{display:flex;gap:20px;flex-wrap:wrap;justify-content:center;}"
         ".section{border:1px solid #000000;padding:15px;border-radius:6px;width:260px;}"
         "h3{margin-bottom:10px;color:#000000;}"
         "p{margin:5px 0;font-size:14px;}"
         "input[type='number']{padding:4px 8px;border:1px solid #000000;border-radius:2px;width:80px;}"
         "input[type='submit']{padding:6px 16px;background:#000000;color:#fff;border:1px solid #000000;border-radius:2px;cursor:pointer;}"
         "</style></head><body>"
         "<div class='container'>"
         "<div class='section'><h3>Networks</h3>" +
         list +
         "</div>"
         "<div class='section'><h3>Setting</h3>"
         "<p>Current Delay: " +
         String(blink_interval) + " ms</p>"
         "<form action='/set-delay' method='GET'>"
         "Delay (ms): <input type='number' name='ms' value='" +
         String(blink_interval) + "' required><br><br>"
         "<input type='submit' value='Submit'>"
         "</form></div>"
         "</div></body></html>";
}

void handleRoot()
{
  server.send(200, "text/html", Page());
}

void handleSetDelay()
{
  if (server.hasArg("ms"))
  {
    blink_interval = server.arg("ms").toInt();
    if (blink_interval < 50)
      blink_interval = 50;
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup()
{
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(SECRET_SSID, SECRET_PASS);
  WiFi.scanNetworks(true, false);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
  server.on("/", handleRoot);
  server.on("/set-delay", handleSetDelay);
  server.begin();
}

void loop()
{
  server.handleClient();
  unsigned long current_rate = millis();
  if (current_rate - previous_rate >= (unsigned long)blink_interval)
  {
    previous_rate = current_rate;
    ledState = !ledState;
    digitalWrite(led, ledState);
  }
}