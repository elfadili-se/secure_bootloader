#include <stdint.h>
#include "ecc.h"


// === Clé publique ECC (secp160r1 = 40 octets) ===
// Remplace ces valeurs par ceux générés par ton script Python (courbe secp160r1)
static const uint8_t public_key[40] = {
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef, 0x01, 0x23,
    0x45, 0x67, 0x89, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00,
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa,
    0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00, 0x12, 0x34, 0x56, 0x78
};
   
/*
/ === Fonction principale de vérification ===
int verify_signature(const uint8_t *firmware, uint32_t firmware_len, const uint8_t *signature) {
    const struct uECC_Curve_t *curve = uECC_secp160r1();
    // signature = 40 octets (2 x 20) pour secp160r1
    return uECC_verify(public_key, firmware, firmware_len, signature, curve);
}*/
int verify_signature(const uint8_t *firmware, uint32_t firmware_len,
                     const uint8_t *signature, EccPoint *public_key) {
    uint8_t r[NUM_ECC_DIGITS];
    uint8_t s[NUM_ECC_DIGITS];

    // Split the signature into r and s
    memcpy(r, signature, NUM_ECC_DIGITS);
    memcpy(s, signature + NUM_ECC_DIGITS, NUM_ECC_DIGITS);

    // Call your library's verify function
    return ecdsa_verify(public_key, (uint8_t *)firmware, r, s);
}




// === Stub main pour générer un ELF/HEX valide ===
int main(void) {
    while (1) {;}
}
