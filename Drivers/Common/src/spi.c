/* Simple SPI wrapper implementation using STM32 HAL */
#include "spi.h"
#include "global.h"

void spi_init(SPI_HandleTypeDef *hspi) {
	if (HAL_SPI_Init(hspi) != HAL_OK) {
		Error_Handler();
	}
}

HAL_StatusTypeDef spi_transmit_receive(SPI_HandleTypeDef *hspi, uint8_t *tx, uint8_t *rx, uint16_t size, uint32_t timeout) {
	return HAL_SPI_TransmitReceive(hspi, tx, rx, size, timeout);
}
