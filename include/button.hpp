#include <Arduino.h>

class Button {
public:
    static const uint8_t BUTTON_PORT = 47;

private:
    static const unsigned long DEBOUNCE_DELAY = 30;

public:
    static bool isButtonPressed();

    static void buttonUpdate();

private:
    static bool was_button_pushed;
    static unsigned long last_debounce_time;
};
