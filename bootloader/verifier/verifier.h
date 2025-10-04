#ifndef VERIFIER_H
#define VERIFIER_H

#include <stdint.h>

int verify_signature(const uint8_t *msg, uint32_t msg_len,
                     const uint8_t *sig, EccPoint *public_key);

#endif