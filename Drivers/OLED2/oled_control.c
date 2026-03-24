
#include "bitmap.h"
#include "oled_control.h"
#include "ssd1306.h"
#include "fonts.h"
#include <stdio.h>

char tempStr[7];
char setTempStr[7];

void ssd1306_bootAnime(){
	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0, 0, reze1, 128, 64, 1);
	  SSD1306_UpdateScreen();
	  HAL_Delay(100);

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0, 0, reze2, 128, 64, 1);
	  SSD1306_UpdateScreen();
	  HAL_Delay(100);

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0, 0, reze3, 128, 64, 1);
	  SSD1306_UpdateScreen();
	  HAL_Delay(100);

	  SSD1306_Clear();
	  SSD1306_DrawBitmap(0, 0, reze4, 128, 64, 1);
	  SSD1306_UpdateScreen();
	  HAL_Delay(500);

	  SSD1306_Fill(SSD1306_COLOR_WHITE);
	  SSD1306_GotoXY (35,5);
	  SSD1306_Puts ("HEAT", &Font_16x26, 0);
	  SSD1306_GotoXY (40, 35);
	  SSD1306_Puts ("BOX", &Font_16x26, 0);
	  SSD1306_UpdateScreen();
}

void ssd1306_stateDisplay(int16_t set_temp, char *relay_state){
	sprintf(tempStr, "%d", set_temp);
	SSD1306_Fill(SSD1306_COLOR_BLACK);
	SSD1306_DrawLine(64, 0, 64, 64, 1);
	SSD1306_DrawLine(0, 26, 128, 26, 1);
	SSD1306_GotoXY (10,5);
	SSD1306_Puts("TEMP", &Font_11x18, 1);
	SSD1306_GotoXY (69,5);
	SSD1306_Puts("STATE", &Font_11x18, 1);
	SSD1306_GotoXY (10, 40);
	SSD1306_Puts(tempStr, &Font_11x18, 1);
	SSD1306_GotoXY (80, 40);
	SSD1306_Puts(relay_state, &Font_11x18, 1);

























































































































































































































































































































































































































































	SSD1306_UpdateScreen();
}

void ssd1306_setTempDisplay(int8_t pre_set_temp){
	sprintf(setTempStr, "%d", pre_set_temp);
	SSD1306_Fill(SSD1306_COLOR_BLACK);
	SSD1306_GotoXY (40, 5);
	SSD1306_Puts(setTempStr, &Font_16x26, 1);
	SSD1306_GotoXY (80, 5);
	SSD1306_Putc(127, &Font_16x26, 1);
	SSD1306_GotoXY (5, 50);
	SSD1306_Puts("UP    DOWN    FIX", &Font_7x10, 1);
	SSD1306_UpdateScreen();
}
