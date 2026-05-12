/*
 * oled_contol.h
 *
 *  Created on: Mar 21, 2026
 *      Author: tlavl
 */
#include <stdint.h>

#ifndef OLED2_OLED_CONTROL_H_
#define OLED2_OLED_CONTROL_H_


#define SET_TEMP_DISPLAY_TIME 5000


extern int8_t set_temp;
extern int8_t pre_set_temp;


void ssd1306_bootAnime();

void ssd1306_stateDisplay(int16_t set_temp, char *relay_state);

void ssd1306_setTempDisplay(int8_t pre_set_temp);

#endif /* OLED2_OLED_CONTROL_H_ */
