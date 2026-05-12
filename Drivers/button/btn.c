/*
 * btn.c
 *
 *  Created on: May 11, 2026
 *      Author: tlavl
 */


#include <btn.h>




btnFlag_t btnFlag[MAX_BTN_CH] =
{
	{false},
	{false},
	{false}
};



void btnInit(void)
{
	for(int i=0; i<MAX_BTN_CH; i++)
	{
		btnFlag[i].flag = false;
	}
}


void btnFlagUp(uint32_t ch)
{
	btnFlag[ch].flag = true;
}


void btnFlagDown(uint32_t ch)
{
	btnFlag[ch].flag = false;
}
