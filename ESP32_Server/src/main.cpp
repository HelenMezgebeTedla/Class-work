#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

WebServer myServer(80);

const char * SSID = "ANITAB LAB";
const char * pass = "Akirachix@2011";

String page(){
  return
  "<!DOCTYPE html>"
  "<html lang='en'>"
  "<head>"
    "<title>Girl In Tech Portfolio</title>"
    "<style>"
      "body { font-family: 'Segoe UI', sans-serif; margin: 0; padding: 20px; background: #FFF0F5; color: #4A2E35; }"
      "header { background: #FFB6C1; color: #fff; text-align: center; padding: 25px; border-radius: 16px 16px 0 0; }"
      "header h1 { margin: 0; font-size: 28px; font-weight: 600; }"
      "nav ul { list-style: none; padding: 0; display: flex; gap: 20px; justify-content: center; margin-top: 15px; }"
      "nav a { color: #FFF0F5; text-decoration: none; font-weight: bold; font-size: 14px; }"
      ".home-page { background: #ffffff; padding: 30px; border-radius: 0 0 16px 16px; box-shadow: 0 4px 15px rgba(255, 182, 193, 0.2); }"
      "h2 { color: #FF69B4; font-size: 24px; margin-top: 0; }"
      ".quote { font-style: italic; color: #8B656B; border-left: 3px solid #FFB6C1; padding-left: 10px; margin: 15px 0; }"
      ".dashboard { display: flex; gap: 15px; margin-top: 25px; }"
      ".card { flex: 1; background: #FFF5F7; padding: 20px; border-radius: 12px; border: 1px solid #FFE4E1; text-align: center; }"
      ".card h3 { color: #DB7093; margin-top: 0; font-size: 16px; }"
      ".card p { font-size: 22px; font-weight: bold; color: #4A2E35; margin: 10px 0; }"
      ".btn-link { display: inline-block; background: #FF69B4; color: white; border: none; padding: 10px 20px; border-radius: 20px; cursor: pointer; font-size: 14px; font-weight: bold; text-decoration: none; }"
    "</style>"
  "</head>"
  "<body>"
    "<header>"
      "<h1> Princess Code & Circuits </h1>"
      "<nav>"
         "<ul>"
          "<li><a href='#'>About Me</a></li>"
          "<li><a href='#'>My Projects</a></li>"
          "<li><a href='#'>Contact</a></li>"
         "</ul>"
      "</nav>"
    "</header>"
    "<main>"
      "<section class='home-page'>"
        "<h2>Hi my name is Helen Mezgebe, I'm a Girl Learning IoT! </h2>"
        "<p>Welcome to my tech diary workspace. I am currently learning how to bridge the gap between software code structures and real physical hardware engineering nodes using my ESP32 development board.</p>"
        "<p class='quote'>\"Who says hardware can't be glamorous? Coding my path, one sensor at a time.\"</p>"
        "<div class='dashboard'>"
           "<div class='card'>"
             "<h3>Lab Status Tracker</h3>"
             "<p>Learning </p>"
           "</div>"
           "<div class='card'>"
             "<h3>Hardware Interaction</h3>"
             "<p style='margin-bottom:15px;'>Interact with my workspace LED below</p>"
             "<a href='/me' class='btn-link'>Toggle Light </a>"
           "</div>"
        "</div>"
       "</section>"
     "</main>"
    "<footer>Created with Love |Email: helenmezgebe@gmail.com</footer>"
  "</body>"
  "</html>";
}

void handleRoot(){
  myServer.send(200, "text/html", page());
}

void handleMe(){
  digitalWrite(2, !digitalRead(2));
  myServer.sendHeader("location", "/");
  myServer.send(303);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, pass);
  pinMode(2, OUTPUT);

  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(1000);
  }
  Serial.print("Connected! IP Address: ");
  Serial.println(WiFi.localIP());
  
  myServer.on("/", handleRoot);
  myServer.on("/me", handleMe);
  myServer.begin();
}

void loop() {
  myServer.handleClient();
}
