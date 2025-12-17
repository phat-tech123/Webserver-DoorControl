#include "mainserver.h"
#include "global.h"

// ==================
// Globals
// ==================
bool isAPMode = true;
String wifi_ssid = "";
String wifi_password = "";
unsigned long connect_start_ms = 0;
bool connecting = false;

WebServer server(80);


// ==================
// Handlers
// ==================


void handleRoot() {
    String page = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>BK Login</title>
<style>
    body {
        margin: 0;
        font-family: Arial, sans-serif;
        background: #f5f7fb;
        display: flex;
        flex-direction: column;
        align-items: center;
        padding: 24px;
    }
    .container {
        background: white;
        width: 100%;
        max-width: 400px;
        padding: 24px;
        border-radius: 16px;
        box-shadow: 0 8px 20px rgba(0,0,0,0.07);
        margin-bottom: 24px;
    }
    .logo {
        text-align: center;
        margin-bottom: 20px;
    }
    h2 {
        text-align: center;
        color: #012a6b;
        font-weight: 700;
    }
    label {
        font-weight: bold;
        margin-top: 12px;
        display: block;
    }
    input {
        width: 100%;
        padding: 10px;
        font-size: 15px;
        border: 1px solid #ccc;
        border-radius: 8px;
        margin-top: 5px;
        box-sizing: border-box;
    }
    button {
        margin-top: 20px;
        width: 100%;
        padding: 12px;
        border: none;
        background: #012a6b;
        color: white;
        font-size: 16px;
        border-radius: 8px;
        cursor: pointer;
    }
    button:hover {
        background: #00348b;
    }
    footer {
        text-align: center;
        opacity: 0.7;
        font-size: 14px;
        margin-top: 16px;
    }
</style>
</head>
<body>
<div class="container">
    <div class="logo">
        <svg width="90" height="90" viewBox="0 0 512 512">
            <rect width="512" height="512" rx="20" fill="#012a6b"/>
            <text x="50%" y="50%" font-size="180" fill="white" font-family="Arial" text-anchor="middle" dominant-baseline="middle">
                BK
            </text>
        </svg>    
    </div>

    <h2>ĐĂNG NHẬP</h2>

    <form action="/connect" method="POST">
        <label>Email / Mã cán bộ</label>
        <input type="text" name="email" required>

        <label>Mật khẩu</label>
        <input type="password" name="password" required>

        <button type="submit">Đăng nhập</button>
    </form>

    <footer>Trường Đại Học Bách Khoa — ĐHQG TP.HCM</footer>
</div>
</body>
</html>
    )rawliteral";

    server.send(200, "text/html", page);
}


void handleFileRequest() {
    server.send(404, "text/plain", "File Not Found. Use root '/'");
}

// ==================
// WiFi connect handler
// ==================

void handleConnect() {
    String email = server.arg("email");
    String password = server.arg("password");

    Serial.println("Email: " + email);
    Serial.println("Password: " + password);

    doorOpen = (email == "admin" && password == "1234");

    if(doorOpen) {
        
        Serial.println("Opened Door");
        server.send(200, "text/html", R"rawliteral(
            <!DOCTYPE html>
            <html>
            <head>
                <meta charset="UTF-8">
                <title>Success</title>
                <style>
                    body {
                        font-family: Arial;
                        display: flex;
                        justify-content: center;
                        align-items: center;
                        height: 100vh;
                        background: #f5f7fb;
                    }
                    .box {
                        background: white;
                        padding: 24px;
                        border-radius: 16px;
                        box-shadow: 0 8px 20px rgba(0,0,0,0.07);
                        text-align: center;
                    }
                    h1 { color: #012a6b; }
                </style>
            </head>
            <body>
                <div class="box">
                    <h1>MỞ CỬA THÀNH CÔNG!</h1>
                </div>
            </body>
            </html>
        )rawliteral");
    } else {
        server.sendHeader("Location", "/?error=1");
        server.send(302, "text/plain", "");
    }
}



// ==================
// Setup WebServer
// ==================
void setupServer() {
    server.on("/", HTTP_GET, handleRoot);
    server.on("/connect", HTTP_POST, handleConnect);
    server.onNotFound(handleFileRequest);
    server.begin();
}

// ==================
// Setup WiFi AP
// ==================
void startAP() {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.print("AP IP address: ");
    Serial.println(WiFi.softAPIP());
    isAPMode = true;
    connecting = false;
}

// ==================
// Main server task
// ==================
void main_server_task(void *pvParameters){
    pinMode(BOOT_PIN, INPUT_PULLUP);
    startAP();
    setupServer();

    while(1){
        server.handleClient();

        // Serial.println(WiFi.softAPIP());
        // nút BOOT để quay lại AP Mode
        if(digitalRead(BOOT_PIN) == LOW){
            vTaskDelay(100 / portTICK_PERIOD_MS);
            if(digitalRead(BOOT_PIN) == LOW){
                if(!isAPMode){
                    startAP();
                    setupServer();
                }
            }
        }

        // STA Mode
        if(connecting){
            if(WiFi.status() == WL_CONNECTED){
                Serial.print("STA IP address: ");
                Serial.println(WiFi.localIP());
                isAPMode = false;
                connecting = false;
            } else if(millis() - connect_start_ms > 10000){ // timeout 10s
                Serial.println("WiFi connect failed! Back to AP.");
                startAP();
                setupServer();
                connecting = false;
            }
        }

        vTaskDelay(200 / portTICK_PERIOD_MS); // tránh watchdog reset
    }
}
