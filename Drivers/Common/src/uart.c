
#include "uart.h"
#include "global.h"

static RingBuffer uart_rx;

void rx_buffer_init(RingBuffer *r_buffer) {
    r_buffer->head = 0;
    r_buffer->tail = 0;
    memset(r_buffer->buffer, 0, RX_BUFFER_SIZE);
}

void push(RingBuffer *r_buffer, uint8_t new_value) {
    uint16_t new_head = (unsigned int)(r_buffer->head + 1) % RX_BUFFER_SIZE;
    if (new_head != r_buffer->tail) {
        r_buffer->buffer[r_buffer->head] = new_value;
        r_buffer->head = new_head;
    }
}

bool pop(RingBuffer *r_buffer, uint8_t *out) {
    if (r_buffer->head == r_buffer->tail) {
        return false;
    }
    *out = r_buffer->buffer[r_buffer->tail];
    r_buffer->tail = (unsigned int)(r_buffer->tail + 1) % RX_BUFFER_SIZE;
    return true;
}

uint8_t bytes_left(RingBuffer *r_buffer) {
    if (r_buffer->head >= r_buffer->tail)
        return (uint8_t)(r_buffer->head - r_buffer->tail);
    return (uint8_t)(RX_BUFFER_SIZE - (r_buffer->tail - r_buffer->head));
}

void uart_init(UART_HandleTypeDef *huart) {
    huart->Instance = USART1;
    huart->Init.BaudRate = 115200;
    huart->Init.WordLength = UART_WORDLENGTH_8B;
    huart->Init.StopBits = UART_STOPBITS_1;
    huart->Init.Parity = UART_PARITY_NONE;
    huart->Init.Mode = UART_MODE_TX_RX;
    huart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart->Init.OverSampling = UART_OVERSAMPLING_16;
    huart->Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart->AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

    if (HAL_UART_Init(huart) != HAL_OK) {
        Error_Handler();
    }
}

void uart_isr(UART_HandleTypeDef *huart) {
    /* Simple ISR stub: read RX register when available */
    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_RXNE)) {
        uint8_t c = (uint8_t)(huart->Instance->RDR & 0xFF);
        push(&uart_rx, c);
    }
}

