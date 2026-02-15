#ifndef SENDATCOMMAND_H
#define SENDATCOMMAND_H

#include <Arduino.h>
#include <SoftwareSerial.h>

// 声明外部软串口对象
extern SoftwareSerial gpsSerial;

// 函数声明
void clearSerialBuffer();
void sendCommand(String command, String description);
String receiveResponse(unsigned long timeout, String description);
String sendATCommand(String command, String description = "", unsigned long timeout = 1000);

#endif