#ifndef MAINSERVER_H
#define MAINSERVER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ==================
// User Config
// ==================
#define BOOT_PIN 0  // nút nhấn để quay lại AP Mode, thay theo board
#define AP_SSID "ESP32-IOTWebServer"
#define AP_PASS "12345678"

// ==================
// Globals
// ==================
extern WebServer server;

extern bool isAPMode;
extern String wifi_ssid;
extern String wifi_password;
extern unsigned long connect_start_ms;
extern bool connecting;

// ==================
// Functions
// ==================
void startAP();
void setupServer();
void handleRoot();
void handleFileRequest();
void handleConnect();
void main_server_task(void *pvParameters);

#endif
