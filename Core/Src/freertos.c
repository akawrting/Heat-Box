/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "btn.h"
#include "ds18b20.h"
#include "ds18b20_control.h"
#include "fnd_controller.h"
#include "bitmap.h"
#include "oled_control.h"

int count = 0;
int real_temp = 0;
uint32_t display_start_time = -10000;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for OLED */
osThreadId_t OLEDHandle;
const osThreadAttr_t OLED_attributes = {
  .name = "OLED",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for button */
osThreadId_t buttonHandle;
const osThreadAttr_t button_attributes = {
  .name = "button",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityRealtime,
};
/* Definitions for getTemp */
osThreadId_t getTempHandle;
const osThreadAttr_t getTemp_attributes = {
  .name = "getTemp",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for FND */
osThreadId_t FNDHandle;
const osThreadAttr_t FND_attributes = {
  .name = "FND",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityRealtime,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTask02(void *argument);
void StartTask03(void *argument);
void StartTask04(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of OLED */
  OLEDHandle = osThreadNew(StartDefaultTask, NULL, &OLED_attributes);

  /* creation of button */
  buttonHandle = osThreadNew(StartTask02, NULL, &button_attributes);

  /* creation of getTemp */
  getTempHandle = osThreadNew(StartTask03, NULL, &getTemp_attributes);

  /* creation of FND */
  FNDHandle = osThreadNew(StartTask04, NULL, &FND_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
//  uint32_t display_start_time = HAL_GetTick();
	char *relay_state = "OFF";

  for(;;)
  {
	  if(HAL_GetTick()-display_start_time <= SET_TEMP_DISPLAY_TIME)
	  {
		  ssd1306_setTempDisplay(pre_set_temp);

	  }
	  else {
		  pre_set_temp = set_temp;
		  ssd1306_stateDisplay(set_temp, relay_state);
	  }


    osDelay(100);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTask02 */
/**
* @brief Function implementing the button thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask02 */
void StartTask02(void *argument)
{
  /* USER CODE BEGIN StartTask02 */
  /* Infinite loop */
	uint32_t last_sw1_time = 0;
	uint32_t last_sw2_time = 0;
	uint32_t last_sw3_time = 0;
	bool oledState = true;
  for(;;)
  {
	if (btnFlag[BTN_UP].flag == true)
	{
		if ((HAL_GetTick() - last_sw1_time) > BTN_DEBOUNCE)
		{
			pre_set_temp += 5;
//			ssd1306_setTempDisplay(pre_set_temp);
			oledState = false;
			last_sw1_time = HAL_GetTick();
			display_start_time = HAL_GetTick();
		}
		btnFlagDown(BTN_UP);
	}


	if (btnFlag[BTN_DOWN].flag == true)
	{
		if ((HAL_GetTick() - last_sw2_time) > BTN_DEBOUNCE)
		{
			pre_set_temp -= 5;
//			ssd1306_setTempDisplay(pre_set_temp);
			oledState = false;
			last_sw2_time = HAL_GetTick();
			display_start_time = HAL_GetTick();
		}
		btnFlagDown(BTN_DOWN);
	}

	if (btnFlag[BTN_FIX].flag == true)
	{
		set_temp = pre_set_temp;
//		ssd1306_stateDisplay(set_temp, relay_state);
		oledState = true;
		display_start_time = 0;
		btnFlagDown(BTN_FIX);
	}

//	if (oledState == false && (HAL_GetTick() - display_start_time >= SET_TEMP_DISPLAY_TIME))
//	{
//		pre_set_temp = set_temp;
//		ssd1306_stateDisplay(set_temp, relay_state);
//	}

    osDelay(1);
  }
  /* USER CODE END StartTask02 */
}

/* USER CODE BEGIN Header_StartTask03 */
/**
* @brief Function implementing the getTemp thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask03 */
void StartTask03(void *argument)
{
  /* USER CODE BEGIN StartTask03 */
  /* Infinite loop */
  uint32_t temp_count = HAL_GetTick();
  for(;;)
  {


	  if(HAL_GetTick() - temp_count >= 1000){
		  real_temp = ds18b20_measureTemp(&ds18);
		  temp_count = HAL_GetTick();
	  }
    osDelay(1);
  }
  /* USER CODE END StartTask03 */
}

/* USER CODE BEGIN Header_StartTask04 */
/**
* @brief Function implementing the display thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask04 */
void StartTask04(void *argument)
{
  /* USER CODE BEGIN StartTask04 */
  /* Infinite loop */
  for(;;)
  {
	  temp_fnd.n1 = real_temp % 10;
	  temp_fnd.n2 = ((real_temp % 100) / 10);
	  temp_fnd.n3 = ((real_temp % 1000) / 100);
	  temp_fnd.n4 = real_temp / 1000;

  	showEachDigit(temp_fnd.n1, temp_fnd.n2,
  				  temp_fnd.n3, temp_fnd.n4, temp_fnd.digit_count);
  	temp_fnd.digit_count++;
  	if (real_temp < 99 && temp_fnd.digit_count >= 3){
  		temp_fnd.digit_count = 0;
  	}
  	else if (real_temp < 999 && temp_fnd.digit_count >= 4){
  		temp_fnd.digit_count = 0;
  	}
  	else if (temp_fnd.digit_count >=5) {
  		temp_fnd.digit_count = 0;
  	}


    osDelay(1);
  }
  /* USER CODE END StartTask04 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

