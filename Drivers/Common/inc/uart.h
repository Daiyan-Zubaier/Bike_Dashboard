#ifndef UART_H 
#define UART_H 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stm32f1xx_hal.h"

#define RX_BUFFER_SIZE 

typedef struct { 
  uint8_t buffer[RX_BUFFER_SIZE]; 
  volatile uint16_t head; 
  volatile uint16_t tail; 
} RingBuffer; 

void rx_buffer_init(RingBuffer *r_buffer); 

void push(RingBuffer *r_buffer, uint8_t new_value); 

/* True on success, false on failure */
bool pop(RingBuffer *r_buffer, uint8_t *out); 

uint8_t bytes_left(RingBuffer *r_buffer); 

void uart_isr(UART_HandleTypeDef *huart); 

#endif