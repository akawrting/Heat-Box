/*
 * ds18b20_control.h
 *
 *  Created on: Mar 21, 2026
 *      Author: tlavl
 */

#include "ds18b20.h"

#ifndef DS18B20_DS18B20_CONTROL_H_
#define DS18B20_DS18B20_CONTROL_H_

extern ds18b20_t ds18;

int16_t ds18b20_measureTemp(ds18b20_t *handle);

#endif /* DS18B20_DS18B20_CONTROL_H_ */
