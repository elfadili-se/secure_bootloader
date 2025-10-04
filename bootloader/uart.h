#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud);
void uart_send(uint8_t *data, uint16_t len);
void uart_receive(uint8_t *data, uint16_t len);

#endif