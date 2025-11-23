/* Simple SPI wrapper for project */
#ifndef __SPI_H
#define __SPI_H

#include "stm32l4xx_hal.h"
#include <stdint.h>

void spi_init(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef spi_transmit_receive(SPI_HandleTypeDef *hspi, uint8_t *tx, uint8_t *rx, uint16_t size, uint32_t timeout);


#endif /* __SPI_H */
