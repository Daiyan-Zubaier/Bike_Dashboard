
#include "uart.h"
//? Could move ring buffer logic to a seperate file...

/* Ring Buffer Logic */

void rx_buffer_init(RingBuffer *r_buffer) { 
  r_buffer->head = 0; 
  r_buffer->tail = 0;
  memset(r_buffer, 0, sizeof(RX_BUFFER_SIZE)); 
}

void push(RingBuffer *r_buffer, uint8_t new_value) { 
  uint16_t new_head = (unsigned int) (r_buffer->head + 1) % RX_BUFFER_SIZE;
  if (new_head != r_buffer->tail) {
    r_buffer->buffer[r_buffer->head] = new_value; /* wow very readable! */
    r_buffer->head = new_head; 
  }
}

bool pop(ring_buffer_t *r_buffer, uint8_t *out) { 
  if (r_buffer->head == r_buffer->tail) {
    return false; 
  }
  *out = r_buffer->buffer[r_buffer->tail]; 
  uint16_t new_tail = (unsigned int) (r_buffer->tail + 1) % RX_BUFFER_SIZE; 
  return true; 
}

uint8_t bytes_left(RingBuffer *r_buffer) {
  uint8_t bytes_left = (unsigned int) (RX_BUFFER_SIZE - (r_buffer->head + r_buffer->tail)) % RX_BUFFER_SIZE; 
}

/* UART Logic */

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

  if (HAL_UART_Init(huart != HAL_OK)) {
    __disable_irq();
    while (1)
  }
}

//? Could change current UART impl to use DMA instead, if needed and motivated enough
void uart_isr(UART_HandleTypeDef *huart, RingBuffer *r_buffer) { 
  uint32_t status_flags = READ_REG(huart->Instance->SR); 
  uint32_t interrupts_enabled = READ_REG(huart->Instance->CR); 

  if (((status_flags & USART_ISR_RXNE) != RESET) && ((interrupts_enabled & USART_CR1_RXNEIE) != RESET)) { 
    /* Below lines needed to clear flags */
		huart->Instance->SR; /* Read status register */
		unsigned char c = huart->Instance->DR; /* Read data register */
		push(&uart_rx, c); 
  }
}

