/*
 * ina219.h
 *
 *  Created on: Dec 31, 2026
 *      Author: allan
 */

#ifndef INC_INA219_H_
#define INC_INA219_H_

#include "main.h"

int ina219_init(I2C_HandleTypeDef *bus);
int ina219_read(I2C_HandleTypeDef *bus, float *bus_v, float *current_ma);


#endif /* INC_INA219_H_ */
