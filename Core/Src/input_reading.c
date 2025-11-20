

#include "main.h"
#include "input_reading.h"
#define NO_OF_BUTTONS                3

#define DURATION_FOR_AUTO_INCREASING 50

#define BUTTON_IS_PRESSED   GPIO_PIN_SET

#define BUTTON_IS_RELEASED  GPIO_PIN_RESET

static GPIO_PinState buttonBuffer[NO_OF_BUTTONS] = {BUTTON_IS_RELEASED};

static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS];

static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS];

static uint8_t  flagForButtonPress1s[NO_OF_BUTTONS] = {0};

static uint16_t counterForButtonPress1s[NO_OF_BUTTONS] = {0};

uint16_t Button_List[3] = {
		Button_Select_Pin,
		Button_Increase_Pin,
		Button_Summit_Pin
};


void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {

        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];

        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(GPIOB, Button_List[i]);

        buttonBuffer[i] = debounceButtonBuffer1[i];


        if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
            if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                counterForButtonPress1s[i]++;
            } else {
                flagForButtonPress1s[i] = 1;
                // TODO: add your long-press action here
               Increase_value = (Increase_value + 1) % 100;






            }
        } else {
            counterForButtonPress1s[i] = 0;
            flagForButtonPress1s[i] = 0;
        }
    }
}


unsigned char is_button_pressed(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0xFF;
    return (flagForButtonPress1s[index] == 1);
}
