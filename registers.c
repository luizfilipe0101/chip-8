#include <stdint.h>

uint8_t MEM[0x1FFF]   = {0};
uint8_t  reg_file[16] = {0};
uint8_t  DT           =  0 ;
uint16_t STK[16]      = {0};
uint8_t  VRAM[256]    = {0};
uint16_t IR           =  0 ;
uint16_t PC           =  0x200;
int8_t   SP           = -1 ;