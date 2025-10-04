#include <avr/io.h>
#include <avr/interrupt.h>
#include <stddef.h>
#include "uart.h"
#include "flash_utils.h"
#include "verifier/verifier.h"
#include "verifier/ecc.h"  // Contient la définition de EccPoint

// ==============================
// CONSTANTS
// ==============================
#define PAGE_SIZE 128   // Taille d'une page flash
#define SIG_SIZE 48     // Taille de la signature (ECC P-192 ~ 48 bytes)

// ==============================
// BOOTLOADER PUBLIC KEY
// ==============================
EccPoint public_key = {
    .x = {37, 229, 202, 43, 180, 117, 19, 186, 223, 247, 125, 64,
          160, 148, 145, 77, 128, 12, 186, 215, 23, 213, 186, 90},
    .y = {238, 251, 47, 8, 200, 205, 154, 163, 54, 176, 158, 137,
          42, 251, 65, 57, 255, 107, 235, 52, 52, 79, 64, 132}
};

// ==============================
// FUNCTION DECLARATIONS
// ==============================
void boot_main(void) __attribute__((naked)) __attribute__((section(".bootloader")));
int verify_signature(const uint8_t *firmware, uint32_t firmware_len, const uint8_t *signature, EccPoint *public_key);

// ==============================
// BOOTLOADER MAIN FUNCTION
// ==============================
void boot_main(void) {
    uint8_t buffer[PAGE_SIZE];    // Page flash
    uint8_t signature[SIG_SIZE];  // Signature reçue
    uint32_t addr = 0;            // Adresse flash courante

    // Init UART et interruptions
    uart_init(9600);
    sei();

    // Boucle de réception du firmware
    while (addr < FLASHEND) {
        uart_receive(buffer, PAGE_SIZE);
        uart_receive(signature, SIG_SIZE);

        // Vérification de la signature
        if (verify_signature(buffer, PAGE_SIZE, signature, &public_key)) {
            flash_write_page(addr, buffer);    // Écriture dans la flash
            uart_send((uint8_t *)"OK", 2);
            addr += PAGE_SIZE;
        } else {
            uart_send((uint8_t *)"ERR", 3);
            break;
        }
    }

    // Saut vers l'application principale
    void (*app_start)(void) = (void (*)(void))0x0000;
    app_start();
}
