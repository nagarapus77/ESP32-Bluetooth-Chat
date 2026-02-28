#include <WiFi.h>
#include <BluetoothSerial.h>
HardwareSerial bt1(2);
BluetoothSerial bt2;
WiFiServer server(80);
String b1 = "";
String b2 = "";
String lap = "";
String chatHistory = "";
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta http-equiv="refresh" content="2">
<style>
body{display:flex;flex-direction:row;justify-content:center;height:100vh;align-items:center;}
.box2{border-style:none;height:400px;width:400px;border-radius:10px;box-shadow:0 0 10px rgba(0,0,0,0.5);padding:5px;overflow: scroll;}
h1{text-align:center;}
</style>
</head>
<body>
<div class="box1">
<h1>Bluetooth Chatting</h1>
<div class="box2">
)rawliteral";


void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
bt1.begin(9600,SERIAL_8N1,16,17);
bt2.begin("INBUILT",true);

WiFi.begin("vivo T3 Pro 5G","123456789");
Serial.print(F("Connecting to WiFi"));

while(WiFi.status() != WL_CONNECTED){
  delay(500);
  Serial.print(F("."));
}
Serial.println(F("\nWiFi Connected"));
Serial.print(F("IP : "));
Serial.println(WiFi.localIP());

server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
if(bt1.available()>0){
  b1=bt1.readStringUntil('\n');
  b1.trim();
  bt2.print("BT1 : ");
  bt2.println(b1);
  Serial.print(F("BT1 : "));
  Serial.println(b1);
  chatHistory += "<p><b>BT1:</b> " + b1 + "</p>";
}

if(bt2.available()>0){
  b2=bt2.readStringUntil('\n');
  b2.trim();
  bt1.print("BT2 : ");
  bt1.println(b2);
  Serial.print(F("BT2 : "));
  Serial.println(b2);
  chatHistory += "<p><b>BT2:</b> " + b2 + "</p>";
}

if(Serial.available()>0){
  lap = Serial.readStringUntil('\n');
  lap.trim();
  Serial.print(F("Send data : "));
  Serial.println(lap);
  bt1.print("Serial Monitor : ");
  bt1.println(lap);
  bt2.print("Serial Monitor : ");
  bt2.println(lap);
  chatHistory += "<p><b>Serial Monitor:</b> " + lap + "</p>";
}


WiFiClient client = server.available();

if(client){
    while(client.connected() && !client.available()){
      delay(1);
    }
    client.read();  

    client.print("HTTP/1.1 200 OK\r\n");
    client.print("Content-type:text/html\r\n");
    client.print("Connection: close\r\n\r\n");

    client.print(htmlPage);
    client.print(chatHistory);
    client.print("</div></div></body></html>");

    client.stop();
  }
  if(chatHistory.length() > 8000){
   chatHistory = "";
}
}
