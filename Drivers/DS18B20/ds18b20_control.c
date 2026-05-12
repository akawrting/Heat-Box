/*
 * ds18b20_control.c
 *
 *  Created on: Mar 21, 2026
 *      Author: tlavl
 */

#include "ds18b20_control.h"

ds18b20_t ds18;

int16_t ds18b20_measureTemp(ds18b20_t *handle){
	int16_t temp_c;
	int16_t real_temp;
	ds18b20_cnv(handle);
    while(ds18b20_is_busy(handle));
    while(!ds18b20_is_cnv_done(handle));
    ds18b20_req_read(handle, 0);
    while(ds18b20_is_busy(handle));
    temp_c = ds18b20_read_c(handle);

    real_temp = (temp_c + 5)/10;       // Rounding

    return real_temp;
}
