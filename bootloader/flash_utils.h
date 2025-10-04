#ifndef FLASH_UTILS_H
#define FLASH_UTILS_H

#include <stdint.h>

void flash_write_page(uint32_t page_addr, uint8_t *data);

#endif
