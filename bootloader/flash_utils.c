#include <avr/io.h>
#include <avr/boot.h>
#include <avr/pgmspace.h>
#include "flash_utils.h"

void flash_write_page(uint32_t page_addr, uint8_t *data) {
    uint16_t i;
    uint32_t addr = page_addr;
    boot_page_erase(addr);
    boot_spm_busy_wait();
    for (i = 0; i < SPM_PAGESIZE; i += 2) {
        uint16_t w = data[i] | (data[i+1] << 8);
        boot_page_fill(addr + i, w);
    }
    boot_page_write(addr);
    boot_spm_busy_wait();
    boot_rww_enable();
}