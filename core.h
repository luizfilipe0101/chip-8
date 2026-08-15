#pragma once

#include <stdint.h>

int load_rom(char *rom, uint8_t *mem, uint16_t mem_init);
uint16_t fetch(uint16_t *pc, uint8_t *mem);