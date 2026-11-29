#include <Arduino.h>
#include <Preferences.h>

#include "storage.hpp"

StorageStatus Storage::getWiFi(String& ssid, String& passwd) {
    Preferences preferences;
    if (!preferences.begin("wifi", false)) return StorageStatus::INIT_FAILED;
    ssid = preferences.getString("ssid", "");
    if (ssid == "") {
        preferences.end();
        return StorageStatus::UNSET;
    }
    passwd = preferences.getString("passwd", "");
    preferences.end();
    return StorageStatus::OK;
}

StorageStatus Storage::putWiFi(const String& ssid, const String& passwd) {
    Preferences preferences;
    if (!preferences.begin("wifi", false)) return StorageStatus::INIT_FAILED;
    preferences.putString("ssid", ssid);
    preferences.putString("passwd", passwd);
    preferences.end();
    return StorageStatus::OK;
}

StorageStatus Storage::getAlarmTime(uint8_t& hours_u, uint8_t& minutes_u) {
    Preferences preferences;
    if (!preferences.begin("alarm", false)) return StorageStatus::INIT_FAILED;
    int16_t hours = preferences.getInt("hours", -1);
    if (hours == -1) { 
        preferences.end();
        return StorageStatus::UNSET;
    }
    else hours_u = (uint8_t)hours;
    int16_t minutes = preferences.getInt("minutes", -1);
    if (minutes == -1) { 
        preferences.end();
        return StorageStatus::UNSET;
    }
    else minutes_u = (uint8_t)minutes;
    preferences.end();
    return StorageStatus::OK;
}

StorageStatus Storage::putAlarmTime(const uint8_t& hours_u, const uint8_t& minutes_u) {
    Preferences preferences;
    if (!preferences.begin("alarm", false)) return StorageStatus::INIT_FAILED;
    preferences.putInt("hours", hours_u);
    preferences.putInt("minutes", minutes_u);
    preferences.end();
    return StorageStatus::OK;
}
