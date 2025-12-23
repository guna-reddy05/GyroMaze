#include <Wire.h>
#include <WiFi.h>
#include <WiFiUdp.h>

// Wi-Fi client settings
const char* ssid = "CarESP"; // AP name of Car ESP32
const char* password = "";   // No password
WiFiUDP udp;
const unsigned int receiverPort = 4210;

// Receiver IP of Car ESP32 AP
IPAddress receiverIP(192,168,4,1); // Default SoftAP IP

// MPU6050
const int MPU_addr = 0x68;
int16_t GyX_raw, GyY_raw, GyZ_raw;
float GyX_rel, GyY_rel;
int32_t GyX_offset=0, GyY_offset=0, GyZ_offset=0;
const int NUM_CALIB=50;
const int THRESH_POS=75;
const int THRESH_NEG=-75;
const int DEAD_ZONE=30;
char activeCommand='S';

void readGyroRaw(){
  Wire.beginTransmission(MPU_addr); Wire.write(0x43); Wire.endTransmission(false);
  Wire.requestFrom(MPU_addr,6);
  GyX_raw = Wire.read()<<8 | Wire.read();
  GyY_raw = Wire.read()<<8 | Wire.read();
  GyZ_raw = Wire.read()<<8 | Wire.read();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);

  // Wake MPU6050
  Wire.beginTransmission(MPU_addr); Wire.write(0x6B); Wire.write(0); Wire.endTransmission(true);
  Wire.beginTransmission(MPU_addr); Wire.write(0x1B); Wire.write(0x18); Wire.endTransmission(true);

  // Calibration
  Serial.println("Calibrating MPU6050...");
  for(int i=0;i<NUM_CALIB;i++){
    readGyroRaw();
    GyX_offset+=GyX_raw; GyY_offset+=GyY_raw; GyZ_offset+=GyZ_raw;
    delay(100);
  }
  GyX_offset/=NUM_CALIB; GyY_offset/=NUM_CALIB; GyZ_offset/=NUM_CALIB;
  Serial.println("Calibration done!");

  // Connect to Car ESP32 AP
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Car ESP32 AP");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
}

void loop() {
  readGyroRaw();
  GyX_rel = GyX_raw - GyX_offset;
  GyY_rel = GyY_raw - GyY_offset;

  char newCommand='S';
  if(abs(GyX_rel)<DEAD_ZONE && abs(GyY_rel)<DEAD_ZONE) newCommand='S';
  else if(abs(GyX_rel) > abs(GyY_rel)){
    if(GyX_rel>THRESH_POS) newCommand='F';
    else if(GyX_rel<THRESH_NEG) newCommand='B';
  } else {
    if(GyY_rel>THRESH_POS) newCommand='R';
    else if(GyY_rel<THRESH_NEG) newCommand='L';
  }

  if(newCommand != activeCommand){
    activeCommand = newCommand;
    udp.beginPacket(receiverIP, receiverPort);
    udp.write(activeCommand);
    udp.endPacket();
    Serial.print("Sent command: "); Serial.println(activeCommand);
  }

  delay(100);
}