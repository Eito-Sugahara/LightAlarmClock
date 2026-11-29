#include <Arduino.h>
#include <time.h>

enum class AlarmState {
    WAITING,
    RINGING,
    STOPPED
};

class LED {
public:
    static const uint8_t LED_PORT = 1;

public:
    static void updateLED(const tm& time_i);

public:
    static AlarmState state;
};
