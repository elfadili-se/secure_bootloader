#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << PB0); // Configure PB0 comme sortie

    while (1) {
        PORTB ^= (1 << PB0); // Toggle PB0
        _delay_ms(500);      // Attendre 500ms
    }

    return 0;
}
