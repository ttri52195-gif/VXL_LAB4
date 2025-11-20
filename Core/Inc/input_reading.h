
#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

extern uint8_t Red_time_actual;
extern uint8_t Green_time_actual;
extern uint8_t Yellow_time_actual;
void button_reading ( void );

unsigned char is_button_pressed ( unsigned char index );
unsigned char is_button_pressed_1s ( unsigned char index );
 #endif /* INC_INPUT_READING_H_ */

