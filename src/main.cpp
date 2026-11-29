#include <Arduino.h>
#include <time.h>
#include <nvs_flash.h>
#include <WiFi.h>

#include "button.hpp"
#include "WiFiManager.hpp"
#include "led.hpp"

const unsigned long REPRESS_DELAY = 450;

unsigned long last_press_time = 0;

void setup() {
    Serial.begin(115200);
    pinMode(Button::BUTTON_PORT, INPUT_PULLUP);
    if (ledcAttach(LED::LED_PORT, 5000, 8)) Serial.println("LedcAttach OK");
    else Serial.println("LedcAttach Failed");

    // Wifi
    esp_err_t err = nvs_flash_init();
    Serial.printf("NVS init: %s\n", esp_err_to_name(err));
    WiFiStatus wifibegin = WiFiManager::begin();
    if (wifibegin == WiFiStatus::OK) {
        configTzTime("JST-9", "ntp.nict.jp");
    }
    if (wifibegin == WiFiStatus::UNSET) {
        WiFiManager::beginSetting();
        Serial.println("Wi-Fi Settings Required");
        String ipText = "IP: " + WiFi.softAPIP().toString();
        Serial.println(ipText);
        String ssidText = "SSID: " + String(WiFiManager::defaultSSID);
        Serial.println(ssidText);
        String passwdText = "Passwd: " + String(WiFiManager::defaultPasswd);
        Serial.println(passwdText);
        Serial.println("Please connect to the id and set up Wi-Fi");
    }
}

void loop() {
    struct tm time_i;
    getLocalTime(&time_i);
    
    if (Button::isButtonPressed()) {
        if (LED::state != AlarmState::RINGING && !WiFiManager::isPageOpened) {
            unsigned long mil = millis();
            if (last_press_time != 0 && mil - last_press_time <= REPRESS_DELAY) {
                WiFiManager::beginSetting();
                last_press_time = 0;
                Serial.println("Setting menu will be published soon");
                String ipText = "IP: " + WiFi.softAPIP().toString();
                Serial.println(ipText);
                String ssidText = "SSID: " + String(WiFiManager::defaultSSID);
                Serial.println(ssidText);
                String passwdText = "Passwd: " + String(WiFiManager::defaultPasswd);
                Serial.println(passwdText);
            } else {
                last_press_time = mil;
            }
        } else {
            LED::state = AlarmState::STOPPED;
            ledcWrite(LED::LED_PORT, 0);
        }
    }
    Button::buttonUpdate();

    if (WiFiManager::isPageOpened) {
        WiFiManager::server.handleClient();
    }

    LED::updateLED(time_i);
}
