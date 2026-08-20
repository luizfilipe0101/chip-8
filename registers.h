#pragma once

#include <stdint.h>

extern uint8_t  MEM[0x1FFF];
extern uint8_t  reg_file[16];
extern uint8_t  DT;
extern uint16_t STK[16];
extern uint8_t  VRAM[256];
extern uint16_t IR;
extern uint16_t PC;
extern int8_t   SP;