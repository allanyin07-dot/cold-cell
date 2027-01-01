/*
 * ina219.c
 *
 *  Created on: Dec 31, 2026
 *      Author: allan
 */

#include "ina219.h"

#define INA219_ADDR (0x40 << 1)

#define REG_CONFIG 0x00
#define REG_BUS_V 0x02
#define REG_CURRENT 0x04
#define REG_CAL 0x05

#define CONFIG_VALUE 0x399F
#define CAL_VALUE 4096

static int write_reg(I2C_HandleTypeDef *bus, uint8_t reg, uint16_t value)
{
    uint8_t data[2];
    data[0] = (value >> 8) & 0xFF;
    data[1] = value & 0xFF;
    return HAL_I2C_Mem_Write(bus, INA219_ADDR, reg, 1, data, 2, 10) == HAL_OK;

}

static int read_reg(I2C_HandleTypeDef *bus, uint8_t reg, uint16_t *value)
{
    uint8_t data[2];

    if (HAL_I2C_Mem_Read(bus, INA219_ADDR , reg , 1, data, 2, 10) != HAL_OK)
    {
        return 0;
    }

    *value = (uint16_t)((data[0] << 8) | data[1]);

    return 1;
}

int ina219_init(I2C_HandleTypeDef *bus)
{
    if (!write_reg(bus, REG_CONFIG, CONFIG_VALUE)) return 0;
    if (!write_reg(bus, REG_CAL, CAL_VALUE)) return 0;
    return 1;
}

int ina219_read(I2C_HandleTypeDef *bus, float *bus_v, float *current_ma)
{
	uint16_t raw_v;
	uint16_t raw_i;
	if (!read_reg(bus, REG_BUS_V, &raw_v)) return 0;
	if (!read_reg(bus, REG_CURRENT, &raw_i)) return 0;
	*bus_v = (raw_v >> 3) * 0.004f;
	*current_ma = (int16_t)raw_i * 0.1f;
    return 1;
}
