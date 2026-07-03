#ifndef MAX30102_H
#define MAX30102_H

#include "stm32f1xx_hal.h"

void max30102_init(I2C_HandleTypeDef *hi2c);
void max30102_read_fifo(uint32_t *red, uint32_t *ir);

#endif
