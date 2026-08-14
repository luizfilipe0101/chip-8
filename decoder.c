#include <stdio.h>
#include <stdint.h>
#include "registers.h"
#include "alu.h"

void decode(uint16_t data)
{
    uint16_t data_dec;
    uint16_t code = 0;

    code = (data >> 12);

}