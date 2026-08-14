#include <stdio.h>
#include <stdint.h>

#include "decoder.h"
#include "opcades.h"

uint16_t ALU(uint8_t code, uint8_t op1, uint8_t op2)
{
     switch (code)
    {
    case 0x0:
        break;

    case 0x1:
        break;

    case 0x2:
        break;

    case 0x3:
        break;

    case 0x4:
        break;

    case 0x5:
        break;
    
    case 0x6:
        break;

    case 0x7:
        op_7xkk(&op1, &op2);
        break;

    case 0x8:
        break;

    case 0x9:
        break;

    case 0xA:
        puts("Eu sei que é tu");
        break;

    case 0xB:
        break;

    case 0xC:
        break;

    case 0xD:
        break;

    case 0xE:
        break;

    case 0xF:
        break;    
    
    }
}