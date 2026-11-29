#include <Arduino.h>
#include "button.hpp"

bool Button::was_button_pushed = false;
unsigned long Button::last_debounce_time = 0;

bool Button::isButtonPressed() {
    unsigned long mil = millis();
    if (digitalRead(BUTTON_PORT) == LOW && !was_button_pushed && mil - last_debounce_time >= DEBOUNCE_DELAY) {
        last_debounce_time = mil;
        return true;
    } else return false;
}

void Button::buttonUpdate() {
    was_button_pushed = digitalRead(Button::BUTTON_PORT) == LOW;
}
