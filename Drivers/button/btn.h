/*
 * btn.h
 *
 *  Created on: May 11, 2026
 *      Author: tlavl
 */

#ifndef BUTTON_BTN_H_
#define BUTTON_BTN_H_

#include "def.h"

#define MAX_BTN_CH			3

#define BTN_UP			    0
#define BTN_DOWN   			1
#define BTN_FIX				2

#define BTN_DEBOUNCE 300

typedef struct
{
	bool flag;
}btnFlag_t;

extern btnFlag_t btnFlag[MAX_BTN_CH];

void btnInit(void);
void btnFlagUp(uint32_t ch);
void btnFlagDown(uint32_t ch);

#endif /* BUTTON_BTN_H_ */
