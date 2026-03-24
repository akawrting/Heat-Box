/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define OW_PIN_Pin GPIO_PIN_5
#define OW_PIN_GPIO_Port GPIOA
#define PA7_SW_TEMP_FIX_Pin GPIO_PIN_7
#define PA7_SW_TEMP_FIX_GPIO_Port GPIOA
#define PA7_SW_TEMP_FIX_EXTI_IRQn EXTI9_5_IRQn
#define PB0_SW_TEMP_UP_Pin GPIO_PIN_0
#define PB0_SW_TEMP_UP_GPIO_Port GPIOB
#define PB0_SW_TEMP_UP_EXTI_IRQn EXTI0_IRQn
#define PB1_SW_TEMP_DOWN_Pin GPIO_PIN_1
#define PB1_SW_TEMP_DOWN_GPIO_Port GPIOB
#define PB1_SW_TEMP_DOWN_EXTI_IRQn EXTI1_IRQn
#define PB10_OLED_I2C2_SCL_Pin GPIO_PIN_10
#define PB10_OLED_I2C2_SCL_GPIO_Port GPIOB
#define PB11_OLED_I2C2_SDA_Pin GPIO_PIN_11
#define PB11_OLED_I2C2_SDA_GPIO_Port GPIOB
#define PB12_SW_ONOFF_Pin GPIO_PIN_12
#define PB12_SW_ONOFF_GPIO_Port GPIOB
#define PB13_SPI2_SCK_Pin GPIO_PIN_13
#define PB13_SPI2_SCK_GPIO_Port GPIOB
#define PB14_SPI2_RCK_Pin GPIO_PIN_14
#define PB14_SPI2_RCK_GPIO_Port GPIOB
#define PB15_SPI2_MOSI_Pin GPIO_PIN_15
#define PB15_SPI2_MOSI_GPIO_Port GPIOB
#define PB5_RELAY_Pin GPIO_PIN_5
#define PB5_RELAY_GPIO_Port GPIOB
#define PB6_LED1_Pin GPIO_PIN_6
#define PB6_LED1_GPIO_Port GPIOB
#define PB7_LED2_Pin GPIO_PIN_7
#define PB7_LED2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
