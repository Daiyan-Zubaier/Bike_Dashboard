#ifndef UART_H 
#define UART_H 

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "stm32l4xx_hal.h"

#define RX_BUFFER_SIZE 256

/* Struct to define ring buffer */
typedef struct {
    uint8_t buffer[RX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer;

/* Initialize the circular buffer */
void rx_buffer_init(RingBuffer *r_buffer);

/* Helper functions for the circular buffer */
void push(RingBuffer *r_buffer, uint8_t new_value);
bool pop(RingBuffer *r_buffer, uint8_t *out);
uint8_t bytes_left(RingBuffer *r_buffer);

/* ISR for UART */
void uart_isr(UART_HandleTypeDef *huart);
/* Initialize UART */
void uart_init(UART_HandleTypeDef *huart);

#endif