#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#include "WiFiManager.hpp"
#include "storage.hpp"

bool WiFiManager::isPageOpened = false;
WebServer WiFiManager::server(80);

void WiFiManager::beginSetting() {
    WiFi.softAP(defaultSSID, defaultPasswd);

    server.on("/", HTTP_GET, [](){ server.send(200, "text/html; charset=utf-8", html); });
    server.on("/wifisave", HTTP_POST, [](){
        String ssid = server.arg("ssid");
        String password = server.arg("password");
        StorageStatus status = Storage::putWiFi(ssid, password);
        if (status == StorageStatus::OK) server.send(200, "application/json", R"({"success":true,"message":"保存が完了しました"})");
        else server.send(200, "application/json", R"({"success":false,"message":"保存に失敗しました"})");
    });
    server.on("/alarmsave", HTTP_POST, [](){
        uint8_t hours = (uint8_t)server.arg("hours").toInt();
        uint8_t minutes = (uint8_t)server.arg("minutes").toInt();
        StorageStatus status = Storage::putAlarmTime(hours, minutes);
        if (status == StorageStatus::OK) server.send(200, "application/json", R"({"success":true,"message":"保存が完了しました"})");
        else server.send(200, "application/json", R"({"success":false,"message":"保存に失敗しました"})");
    });
    server.on("/wifiget", HTTP_GET, [](){
        String ssid, passwd;
        StorageStatus status = Storage::getWiFi(ssid, passwd);
        String res = R"({"ssid":")" + ssid + R"(","passwd":")" + passwd + R"("})";
        if (status == StorageStatus::OK) server.send(200, "application/json", res);
    });
    server.on("/alarmget", HTTP_GET, [](){
        uint8_t HH, MM;
        StorageStatus status = Storage::getAlarmTime(HH, MM);
        String res = R"({"HH":")" + String(HH) + R"(","MM":")" + String(MM) + R"("})";
        if (status == StorageStatus::OK) server.send(200, "application/json", res);
    });

    isPageOpened = true;

    server.begin();
}

WiFiStatus WiFiManager::begin() {
    String ssid, passwd;
    StorageStatus init = Storage::getWiFi(ssid, passwd);
    Serial.printf("StorageStatus: %d\n", static_cast<int>(init));
    Serial.printf("SSID: [%s]\n", ssid.c_str());
    if (init == StorageStatus::UNSET) return WiFiStatus::UNSET;
    if (init == StorageStatus::INIT_FAILED) return WiFiStatus::INIT_FAILED;
    WiFi.begin(ssid, passwd);
    unsigned long start = millis();

    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start >= 10000) {
            return WiFiStatus::UNKNOWN_FAILED;
        }
        delay(100);
    }

    return WiFiStatus::OK;
}
