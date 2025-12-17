#include <Arduino.h>
#include "mainserver.h"
#include "global.h"  // nếu bạn có biến global nào, ví dụ sensor

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Bắt đầu task server ESP32 (FreeRTOS)
    xTaskCreate(
        main_server_task,   // hàm task
        "WebServerTask",    // tên task
        8192,               // stack size
        NULL,               // param
        2,                  // priority
        NULL                // task handle
    );

    Serial.println("Setup completed, web server running...");
}

void loop() {
    delay(1000);
}
