#include <Arduino.h>

enum class StorageStatus {
    OK,
    UNSET,
    INIT_FAILED,
    UNKNOWN_FAILED
};

class Storage {
public:
    static StorageStatus getWiFi(String& ssid, String& passwd);
    static StorageStatus putWiFi(const String& ssid, const String& passwd);

    static StorageStatus getAlarmTime(uint8_t& hours_u, uint8_t& minutes_u);
    static StorageStatus putAlarmTime(const uint8_t& hours_u, const uint8_t& minutes_u);
};
