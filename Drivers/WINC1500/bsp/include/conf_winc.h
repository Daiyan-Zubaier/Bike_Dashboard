/* Configuration for WINC1500 on STM32L4 */
#ifndef CONF_WINC_H
#define CONF_WINC_H

#include "stm32l4xx_hal.h"

/* Select interface: use SPI */
#define CONF_WINC_USE_SPI

/* Reset */
#define CONF_WINC_PIN_RESET_PORT GPIOA
#define CONF_WINC_PIN_RESET_PIN  GPIO_PIN_3

//! Might just drive high always rather than MCU controlled
#define CONF_WINC_PIN_CHIP_ENABLE_PORT GPIOC
#define CONF_WINC_PIN_CHIP_ENABLE_PIN  GPIO_PIN_4 

//? Do I want this?
// #define CONF_WINC_PIN_WAKE_PORT UNKNOWN
// #define CONF_WINC_PIN_WAKE_PIN  UNKNOWN

/* External Interrupt from WINC - PB0 Uses EXTI0 */
#define CONF_WINC_SPI_INT_PORT GPIOB
#define CONF_WINC_SPI_INT_PIN  GPIO_PIN_0
#define CONF_WINC_SPI_INT_IRQn EXTI0_IRQn 
#define CONF_WINC_SPI_INT_PRIORITY 5

/* SPI */
#define CONF_WINC_WINC_SPI        &hspi1
#define CONF_WINC_SPI_MISO_PORT   GPIOA
#define CONF_WINC_SPI_MISO_PIN    GPIO_PIN_6
#define CONF_WINC_SPI_MOSI_PORT   GPIOA
#define CONF_WINC_SPI_MOSI_PIN    GPIO_PIN_7
#define CONF_WINC_SPI_SCK_PORT    GPIOA
#define CONF_WINC_SPI_SCK_PIN     GPIO_PIN_5
#define CONF_WINC_SPI_SS_PORT     GPIOA
#define CONF_WINC_SPI_SS_PIN      GPIO_PIN_4
#define CONF_WINC_SPI_CS_PORT     GPIOA
#define CONF_WINC_SPI_CS_PIN      GPIO_PIN_4

/* Compatibility aliases expected by some wrapper sources */
#ifndef CONF_WINC_SPI
#define CONF_WINC_SPI CONF_WINC_WINC_SPI
#endif

/* Define WAKE pin if not provided - alias to RESET pin to avoid undefined macros
	(adjust if you have a dedicated WAKE pin) */
#ifndef CONF_WINC_PIN_WAKE_PORT
#define CONF_WINC_PIN_WAKE_PORT CONF_WINC_PIN_RESET_PORT
#endif
#ifndef CONF_WINC_PIN_WAKE_PIN
#define CONF_WINC_PIN_WAKE_PIN CONF_WINC_PIN_RESET_PIN
#endif

#endif /* CONF_WINC_H */
