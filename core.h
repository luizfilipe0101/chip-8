#pragma once

#include <stdint.h>

//extern uint8_t MEMORY[4096];    // 0x00 - 0xFFF
//extern const uint8_t  VRAM;
//extern const uint8_t STK;       // Cresce para cima

int load_rom(char *rom, uint8_t *mem, uint16_t mem_init);
uint16_t fetch(uint16_t *pc, uint8_t *mem);
void load_sprite(uint8_t posx, uint8_t posy, uint8_t *sprite, uint8_t size_s, uint8_t * vram, uint8_t *vf);