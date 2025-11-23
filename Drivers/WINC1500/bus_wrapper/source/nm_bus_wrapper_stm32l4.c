/* SPI bus wrapper for STM32L4 to talk to WINC1500 */

#include "nm_bus_wrapper.h"
#include "conf_winc.h"
#include "global.h"
#include "stm32l4xx_hal.h"

/* Export bus capabilities */
tstrNmBusCapabilities egstrNmBusCapabilities = {
    .u16MaxTrxSz = 1600 /* a reasonable default */
};

/* Helper: assert/deassert chip select */
static inline void cs_assert(void)
{
    HAL_GPIO_WritePin(CONF_WINC_SPI_CS_PORT, CONF_WINC_SPI_CS_PIN, GPIO_PIN_RESET);
}
static inline void cs_deassert(void)
{
    HAL_GPIO_WritePin(CONF_WINC_SPI_CS_PORT, CONF_WINC_SPI_CS_PIN, GPIO_PIN_SET);
}

sint8 nm_bus_init(void *pv)
{
    /* SPI peripheral is expected to be initialized by board application (MX_SPIx_Init)
       We only ensure CS pin is deasserted. */
    cs_deassert();
    return 0;
}

sint8 nm_bus_deinit(void)
{
    return 0;
}

sint8 nm_bus_reinit(void *pv)
{
    return nm_bus_init(pv);
}

#ifdef CONF_WINC_USE_SPI
sint8 nm_spi_rw(uint8* pu8Mosi, uint8* pu8Miso, uint16 u16Sz)
{
    HAL_StatusTypeDef st;
    SPI_HandleTypeDef *hspi = CONF_WINC_SPI;

    if (!hspi) return -1;

    cs_assert();

    st = HAL_SPI_TransmitReceive(hspi, pu8Mosi ? pu8Mosi : (uint8_t*)0, pu8Miso, u16Sz, 1000);

    cs_deassert();

    return (st == HAL_OK) ? 0 : -1;
}
#endif

sint8 nm_bus_ioctl(uint8 u8Cmd, void* pvParameter)
{
#ifdef CONF_WINC_USE_SPI
    if (u8Cmd == NM_BUS_IOCTL_RW) {
        tstrNmSpiRw *p = (tstrNmSpiRw*)pvParameter;
        return nm_spi_rw(p->pu8OutBuf, p->pu8InBuf, p->u16Sz);
    }
#endif
    return -1;
}
