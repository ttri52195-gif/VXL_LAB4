#include "main.h"
#include "input_reading.h"

// === Enums và Constants ===
typedef enum {
    BUTTON_RELEASED,
    BUTTON_PRESSED,
    BUTTON_PRESSED_MORE_THAN_1_SECOND
} ButtonState_t;

typedef enum {
    MODE_AUTO = 1,
    MODE_CONFIG_RED = 2,
    MODE_CONFIG_YELLOW = 3,
    MODE_CONFIG_GREEN = 4,
    MODE_MANUAL = 5
} TrafficMode_t;

static ButtonState_t buttonState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};

uint8_t Led_Mode_value = MODE_AUTO;
uint8_t Increase_value = 0;
uint8_t handle = 0;
uint8_t Red_time_actual = 5;
uint8_t Green_time_actual = 3;
uint8_t Yellow_time_actual = 2;

#define MAX_TIME_SUM        99
#define DEFAULT_RED_TIME    5
#define DEFAULT_GREEN_TIME  3
#define DEFAULT_YELLOW_TIME 2

static inline void reset_to_defaults(void) {
    Red_time_actual = DEFAULT_RED_TIME;
    Green_time_actual = DEFAULT_GREEN_TIME;
    Yellow_time_actual = DEFAULT_YELLOW_TIME;
    Increase_value = 0;
    handle = 0;
}

static void handle_button0_action(void) {

    Led_Mode_value++;
    if (Led_Mode_value > MODE_MANUAL) Led_Mode_value = MODE_AUTO;
}

static void handle_button1_action(void) {
    Increase_value = (Increase_value + 1) % 100;
    handle = (handle + 1) % 4;
}

static void handle_button2_action(void) {
    switch(Led_Mode_value) {
        case MODE_CONFIG_RED:
            Red_time_actual += Increase_value;
            break;
        case MODE_CONFIG_YELLOW:
            Yellow_time_actual += Increase_value;
            break;
        case MODE_CONFIG_GREEN:
            Green_time_actual += Increase_value;
            break;
        case MODE_AUTO:
            reset_to_defaults();
            Led_Mode_value = MODE_AUTO;
            return;
    }
    Led_Mode_value = MODE_AUTO;
    Increase_value = 0;
    handle = 0;
}

static void process_button(ButtonState_t *state, uint8_t id) {
    typedef void (*ButtonAction)(void);
    static const ButtonAction actions[3] = {
        handle_button0_action,
        handle_button1_action,
        handle_button2_action
    };

    switch (*state) {
        case BUTTON_RELEASED:
            if (is_button_pressed(id)) {
                *state = BUTTON_PRESSED;
            }
            break;

        case BUTTON_PRESSED:
            if (!is_button_pressed(id)) {
                *state = BUTTON_RELEASED;
                actions[id]();
            } else if (is_button_pressed_1s(id)) {
                *state = BUTTON_PRESSED_MORE_THAN_1_SECOND;
            }
            break;

        case BUTTON_PRESSED_MORE_THAN_1_SECOND:
            if (!is_button_pressed(id)) {
                *state = BUTTON_RELEASED;
                actions[id]();
            }
            break;

        default:
            *state = BUTTON_RELEASED;
            break;
    }
}

void fsm_for_input_processing(void) {
    for(uint8_t i = 0; i < 3; i++) {
        process_button(&buttonState[i], i);
    }

    if (Red_time_actual < (Yellow_time_actual + Green_time_actual)) {
        Red_time_actual = Yellow_time_actual + Green_time_actual;
    }

    if ((Red_time_actual) > MAX_TIME_SUM) {
        reset_to_defaults();
    }
}
