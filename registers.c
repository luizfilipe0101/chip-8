#include <stdint.h>

uint8_t  reg_file[16] = {0};
uint16_t STK[0xF]     = {0};
uint16_t IR           =  0 ;
uint16_t PC           =  0x200;
int8_t   SP           = -1 ;