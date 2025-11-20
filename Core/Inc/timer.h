/*
 * timer.h
 *
 *  Created on: Oct 28, 2025
 *      Author: admin
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

unsigned char isExp();



void HAL_TIM_PeriodElapsedCallback ( TIM_HandleTypeDef * htim );
void  timer_run();
void setTimer0 ( int duration );
unsigned char timer_flag();
#endif /* INC_TIMER_H_ */
