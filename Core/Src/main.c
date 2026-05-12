/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "fnd_controller.h"
#include "ds18b20.h"
#include "ds18b20_control.h"
#include "fonts.h"
#include "ssd1306.h"
#include "bitmap.h"
#include "oled_control.h"
#include "btn.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
//typedef struct {
//	int n1;
//	int n2;
//	int n3;
//	int n4;
//	int digit_count;
//}temp_digit_t;
//
//temp_digit_t temp_fnd;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */




/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

//ds18b20_t ds18;
//int16_t real_temp = 0;
int sw1_flag = 0;
int sw2_flag = 0;
int sw3_flag = 0;
//int8_t set_temp = 30;
//int8_t pre_set_temp = 30;
//uint32_t display_start_time = -10000;
//uint32_t last_sw1_time = 0;
//uint32_t last_sw2_time = 0;
//uint32_t last_sw3_time = 0;
int16_t temp_count=0;
bool heater_state = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

void ds18_tim_cb(TIM_HandleTypeDef *htim);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);
// using printf() via uart
//int _write(int file, char *ptr, int len);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

	// DS18B20 setting
	ow_init_t ow_init_struct;
	ow_init_struct.tim_handle = &htim2;
	ow_init_struct.gpio = PA5_OW_GPIO_Port;
	ow_init_struct.pin = PA5_OW_Pin;
	ow_init_struct.tim_cb = ds18_tim_cb;
	ow_init_struct.rom_id_filter = 0;        // 0 = Accept All, or use a value. (Available if OW_MAX_DEVICE > 1)
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C2_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */


  init_fnd(&hspi2);

  ds18b20_init(&ds18, &ow_init_struct);

  HAL_TIM_Base_Start_IT(&htim2);
  HAL_TIM_Base_Start_IT(&htim3);

  ds18b20_update_rom_id(&ds18);

  SSD1306_Init();
  ssd1306_bootAnime();


//  while(ds18b20_is_busy(&ds18));


  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  char *relay_state = "OFF";
  temp_count = HAL_GetTick();
  /*
  while (1)
  {

	  if(HAL_GetTick() - temp_count >= 1000){
		  real_temp = ds18b20_measureTemp(&ds18);
		  temp_count = HAL_GetTick();
	  }


	  temp_fnd.n1 = real_temp % 10;
	  temp_fnd.n2 = ((real_temp % 100) / 10);
	  temp_fnd.n3 = ((real_temp % 1000) / 100);
	  temp_fnd.n4 = real_temp / 1000;



	  // control relay based on temperature
	  if (HAL_GPIO_ReadPin(PB12_SW_ONOFF_GPIO_Port, PB12_SW_ONOFF_Pin)){
		  if (real_temp < set_temp*10 && heater_state == 0) {
			  HAL_GPIO_WritePin(PB5_RELAY_GPIO_Port, PB5_RELAY_Pin, 1);
			  heater_state = 1;
			  relay_state = "ON";
			  sw1_flag = 0;    // Handling noise from relay
			  sw2_flag = 0;
			  sw3_flag = 0;
		  }
		  else if (real_temp > set_temp*10+50 && heater_state == 1){
			  HAL_GPIO_WritePin(PB5_RELAY_GPIO_Port, PB5_RELAY_Pin, 0);
			  heater_state = 0;
			  relay_state = "OFF";
		  }
	  }
	  else {
		  HAL_GPIO_WritePin(PB5_RELAY_GPIO_Port, PB5_RELAY_Pin, 0);
		  heater_state = 0;
		  relay_state = "OFF";
	  }



	  if(sw1_flag == 1){
		  if ((HAL_GetTick() - last_sw1_time) > BUTTON_DEBOUNCE){
			  pre_set_temp += 5;
			  last_sw1_time = HAL_GetTick();
			  display_start_time = HAL_GetTick();
			  sw1_flag = 0;
		  }
		  sw1_flag = 0;
	  }
	  else if(sw2_flag == 1){
		  if ((HAL_GetTick() - last_sw2_time) > BUTTON_DEBOUNCE){
			  pre_set_temp -= 5;
			  last_sw2_time = HAL_GetTick();
			  display_start_time = HAL_GetTick();
			  sw2_flag = 0;
		  }
		  sw2_flag = 0;
	  }


	  if(HAL_GetTick()-display_start_time <= SET_TEMP_DISPLAY_TIME){
		  ssd1306_setTempDisplay(pre_set_temp);
		  if(sw3_flag == 1){
			  set_temp = pre_set_temp;
			  ssd1306_stateDisplay(set_temp, relay_state);
			  display_start_time = 0;
			  sw3_flag = 0;
		  }
	  }
	  else {
		  pre_set_temp = set_temp;
		  ssd1306_stateDisplay(set_temp, relay_state);
	  }
	  sw3_flag = 0;*/




    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void ds18_tim_cb(TIM_HandleTypeDef *htim)
{
    ow_callback(&ds18.ow);
}

/*void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM3)
    {

//    	send_port(0xA4, 0b0001);
    	//divide temperature_show() because it hold ISR too long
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
    }
}*/

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == PB0_SW_TEMP_UP_Pin){
//		sw1_flag = 1;
		btnFlagUp(0);
	}
	else if(GPIO_Pin == PB1_SW_TEMP_DOWN_Pin){
//		sw2_flag = 1;
		btnFlagUp(1);
	}
	else if(GPIO_Pin == PA7_SW_TEMP_FIX_Pin){
//		sw3_flag = 1;
		btnFlagUp(2);
	}
}


//int _write(int file, char *ptr, int len)
//{
//    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
//    return len;
//}

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM4 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
	if(htim->Instance == TIM3)
	{

	//    	send_port(0xA4, 0b0001);
		//divide temperature_show() because it hold ISR too long
//		showEachDigit(temp_fnd.n1, temp_fnd.n2,
//					  temp_fnd.n3, temp_fnd.n4, temp_fnd.digit_count);
//		temp_fnd.digit_count++;
//		if (real_temp < 99 && temp_fnd.digit_count >= 3){
//			temp_fnd.digit_count = 0;
//		}
//		else if (real_temp < 999 && temp_fnd.digit_count >= 4){
//			temp_fnd.digit_count = 0;
//		}
//		else if (temp_fnd.digit_count >=5) {
//			temp_fnd.digit_count = 0;
//		}
	}
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM4)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
