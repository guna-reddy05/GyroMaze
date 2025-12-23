#include <WiFi.h>
#include <WiFiUdp.h>

// Wi-Fi AP settings
const char* ssid = "CarESP"; 
WiFiUDP udp;
unsigned int localPort = 4210;

// Motor pins
const int RIGHT_IN1 = 16;
const int RIGHT_IN2 = 17;
const int LEFT_IN3  = 18;
const int LEFT_IN4  = 19;

void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(RIGHT_IN1, OUTPUT); pinMode(RIGHT_IN2, OUTPUT);
  pinMode(LEFT_IN3, OUTPUT);  pinMode(LEFT_IN4, OUTPUT);

  stopMotors();

  // Start AP
  WiFi.softAP(ssid);
  udp.begin(localPort);
  Serial.println("Car ESP32 AP started. Waiting for commands...");
  Serial.print("AP IP: "); Serial.println(WiFi.softAPIP());
}

void loop() {
  char packet[10];
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(packet, 10);
    packet[len] = 0;
    char command = packet[0];
    Serial.print("Received command: "); Serial.println(command);

    switch(command){
      case 'F': forward(); break;
      case 'B': backward(); break;
      case 'L': left(); break;
      case 'R': right(); break;
      case 'S': stopMotors(); break;
      default: stopMotors(); break;
    }

    delay(200);
    stopMotors();
  }
}

void forward() {
  digitalWrite(RIGHT_IN1,HIGH); digitalWrite(RIGHT_IN2,LOW);
  digitalWrite(LEFT_IN3,HIGH);  digitalWrite(LEFT_IN4,LOW);
}

void backward() {
  digitalWrite(RIGHT_IN1,LOW); digitalWrite(RIGHT_IN2,HIGH);
  digitalWrite(LEFT_IN3,LOW);  digitalWrite(LEFT_IN4,HIGH);
}

void left() {
  digitalWrite(RIGHT_IN1,HIGH); digitalWrite(RIGHT_IN2,LOW);
  digitalWrite(LEFT_IN3,LOW);  digitalWrite(LEFT_IN4,HIGH);
}

void right() {
  digitalWrite(RIGHT_IN1,LOW);  digitalWrite(RIGHT_IN2,HIGH);
  digitalWrite(LEFT_IN3,HIGH);  digitalWrite(LEFT_IN4,LOW);
}

void stopMotors() {
  digitalWrite(RIGHT_IN1,LOW); digitalWrite(RIGHT_IN2,LOW);
  digitalWrite(LEFT_IN3,LOW);  digitalWrite(LEFT_IN4,LOW);
}