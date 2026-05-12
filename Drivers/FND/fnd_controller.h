/*
 * fnd_controller.h
 *
 *  Created on: Feb 19, 2026
 *      Author: tlavl
 */

#ifndef SRC_FND_CONTROLLER_H_
#define SRC_FND_CONTROLLER_H_

#include "main.h"

#define true 1
#define false 0

typedef struct {
	int n1;
	int n2;
	int n3;
	int n4;
	int digit_count;
}temp_digit_t;

extern temp_digit_t temp_fnd;

//void init_fnd(GPIO_TypeDef* SCLK_PORT, uint16_t SCLK_PIN,
//			  GPIO_TypeDef* RCLK_PORT, uint16_t RCLK_PIN,
//			  GPIO_TypeDef* DIO_PORT, uint16_t DIO_PIN);

void init_fnd(SPI_HandleTypeDef *hspi);

void send(uint8_t X);

void send_port(uint8_t X, uint8_t port);

void digit4_show(int n, int replay, int showZero);

void temperature_show(int n, int replay);

void showEachDigit(uint8_t n1, uint8_t n2, uint8_t n3, uint8_t n4, int digit);

#endif /* SRC_FND_CONTROLLER_H_ */
