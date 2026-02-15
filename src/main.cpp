#include <Arduino.h>
#include <SoftwareSerial.h>
#include <sendATCommand.h>

SoftwareSerial gpsSerial;

void setup() {
  // 初始化硬件串口
  Serial.begin(115200);
  while (!Serial) {
    ; // 等待串口就绪
  }
  
  // 初始化软串口（GPS模块）- 设置更大的缓冲区
  gpsSerial.begin(115200, SWSERIAL_8N1, D2, D1, false, 256);
  while (!gpsSerial) {
    ; // 等待软串口就绪
  }
  
}

void loop() {
  sendATCommand("ATI","测试ATI指令");
  delay(1000);
}