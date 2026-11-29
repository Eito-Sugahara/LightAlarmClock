#include <Arduino.h>
#include <time.h>

#include "led.hpp"
#include "storage.hpp"

AlarmState LED::state = AlarmState::WAITING;

void LED::updateLED(const tm& time_i) {
    uint8_t hours, minutes;
    {
        StorageStatus storage = Storage::getAlarmTime(hours, minutes);
        if (storage != StorageStatus::OK) return;
    }

    uint16_t current = time_i.tm_hour * 60 + time_i.tm_min;
    uint16_t target = hours * 60 + minutes;

    uint16_t d_minutes = (target + 1440 - current) % 1440;

    if (d_minutes > 25 && state != AlarmState::RINGING) state = AlarmState::WAITING;

    if (d_minutes <= 25 && state != AlarmState::STOPPED) {
        state = AlarmState::RINGING;
        ledcWrite(LED_PORT, (255 * (25 - d_minutes) / 25));
    }
}
