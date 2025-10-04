#include <avr/io.h>     // Access to the hardware registers of the ATmega microcontroller
#include "uart.h"       // Include custom UART function declarations (your header file)

// Initialize UART with a given baud rate
void uart_init(uint32_t baud) {
    uint16_t ubrr = F_CPU/16/baud - 1;     // Calculate the UBRR value for the desired baud rate
    UBRR0H = ubrr >> 8;                    // Set the high byte of the UBRR register
    UBRR0L = ubrr;                         // Set the low byte of the UBRR register
    UCSR0B = (1<<TXEN0) | (1<<RXEN0);      // Enable UART transmitter (TX) and receiver (RX)
    UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);    // Set data frame: 8 data bits, 1 stop bit, no parity
}

// Send a buffer of data over UART
void uart_send(uint8_t *data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {               // Loop through each byte in the data array
        while (!(UCSR0A & (1 << UDRE0)))              // Wait until the transmit buffer is empty
            ;                                         // (do nothing while waiting)
        UDR0 = data[i];                               // Load the next byte into the UART Data Register to send it
    }
}

// Receive a buffer of data from UART
void uart_receive(uint8_t *data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {             // Loop to receive 'len' bytes
        while (!(UCSR0A & (1 << RXC0)))              // Wait until a byte has been received
            ;                                         // (do nothing while waiting)
        data[i] = UDR0;                              // Read the received byte from the UART Data Register
    }
}
