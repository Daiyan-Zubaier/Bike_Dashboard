/* USER CODE BEGIN Header */
#ifndef __GLOBAL_H
#define __GLOBAL_H

#include "stm32l4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Exported functions ------------------------------------------------------- */
void Error_Handler(void);

/* Exported variables ------------------------------------------------------- */
extern UART_HandleTypeDef huart1;
extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;

#endif /* __GLOBAL_H */
