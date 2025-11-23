/* Custom board support package for STM32L4 to interface WINC1500 via SPI */

#include "nm_bsp.h"
#include "conf_winc.h"
#include "global.h"
#include "stm32l4xx_hal.h"
#include "nm_common.h"

static tpfNmBspIsr gpfIsr = NULL;

/* EXTI callback called by HAL when IRQ pin toggles */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin == CONF_WINC_SPI_INT_PIN) {
		if (gpfIsr) gpfIsr();
	}
}

sint8 nm_bsp_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();

	/* RESET, CHIP_ENABLE, WAKE */
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

	GPIO_InitStruct.Pin = CONF_WINC_PIN_RESET_PIN;
	HAL_GPIO_Init(CONF_WINC_PIN_RESET_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(CONF_WINC_PIN_RESET_PORT, CONF_WINC_PIN_RESET_PIN, GPIO_PIN_RESET);

	GPIO_InitStruct.Pin = CONF_WINC_PIN_CHIP_ENABLE_PIN;
	HAL_GPIO_Init(CONF_WINC_PIN_CHIP_ENABLE_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(CONF_WINC_PIN_CHIP_ENABLE_PORT, CONF_WINC_PIN_CHIP_ENABLE_PIN, GPIO_PIN_RESET);

	GPIO_InitStruct.Pin = CONF_WINC_PIN_WAKE_PIN;
	HAL_GPIO_Init(CONF_WINC_PIN_WAKE_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(CONF_WINC_PIN_WAKE_PORT, CONF_WINC_PIN_WAKE_PIN, GPIO_PIN_RESET);

	/* CS pin */
	GPIO_InitStruct.Pin = CONF_WINC_SPI_CS_PIN;
	HAL_GPIO_Init(CONF_WINC_SPI_CS_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(CONF_WINC_SPI_CS_PORT, CONF_WINC_SPI_CS_PIN, GPIO_PIN_SET);

	/* SPI IRQ pin (falling edge) */
	GPIO_InitStruct.Pin = CONF_WINC_SPI_INT_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(CONF_WINC_SPI_INT_PORT, &GPIO_InitStruct);

	/* Setup NVIC for the EXTI line */
	HAL_NVIC_SetPriority(CONF_WINC_SPI_INT_IRQn, CONF_WINC_SPI_INT_PRIORITY, 0);
	HAL_NVIC_EnableIRQ(CONF_WINC_SPI_INT_IRQn);

	/* bring WINC to known state */
	nm_bsp_reset();

	return M2M_SUCCESS;
}

sint8 nm_bsp_deinit(void)
{
	HAL_GPIO_WritePin(CONF_WINC_PIN_CHIP_ENABLE_PORT, CONF_WINC_PIN_CHIP_ENABLE_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(CONF_WINC_PIN_RESET_PORT, CONF_WINC_PIN_RESET_PIN, GPIO_PIN_RESET);
	return M2M_SUCCESS;
}

void nm_bsp_reset(void)
{
	HAL_GPIO_WritePin(CONF_WINC_PIN_CHIP_ENABLE_PORT, CONF_WINC_PIN_CHIP_ENABLE_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(CONF_WINC_PIN_RESET_PORT, CONF_WINC_PIN_RESET_PIN, GPIO_PIN_RESET);
	nm_bsp_sleep(1);
	HAL_GPIO_WritePin(CONF_WINC_PIN_CHIP_ENABLE_PORT, CONF_WINC_PIN_CHIP_ENABLE_PIN, GPIO_PIN_SET);
	nm_bsp_sleep(10);
	HAL_GPIO_WritePin(CONF_WINC_PIN_RESET_PORT, CONF_WINC_PIN_RESET_PIN, GPIO_PIN_SET);
}

void nm_bsp_sleep(uint32 u32TimeMsec)
{
	HAL_Delay(u32TimeMsec);
}

void nm_bsp_register_isr(tpfNmBspIsr pfIsr)
{
	gpfIsr = pfIsr;
}

void nm_bsp_interrupt_ctrl(uint8 u8Enable)
{
	if (u8Enable) {
		HAL_NVIC_EnableIRQ(CONF_WINC_SPI_INT_IRQn);
	} else {
		HAL_NVIC_DisableIRQ(CONF_WINC_SPI_INT_IRQn);
	}
}