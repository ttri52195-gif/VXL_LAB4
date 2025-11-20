
#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

void display_LED_Mode(uint8_t num);
void display_LED_WE(uint8_t num);
void display_LED_NS(uint8_t num);
void Control_NS(GPIO_PinState  RED_STATE, GPIO_PinState  YELLOW_STATE, GPIO_PinState  GREEN_STATE);
void Control_EW(GPIO_PinState  RED_STATE, GPIO_PinState  YELLOW_STATE, GPIO_PinState  GREEN_STATE);


#endif /* INC_LED_DISPLAY_H_ */
