#include <stdio.h>
#include <stdint.h>

void debug(uint8_t *reg, uint16_t *stk, uint16_t *ir, uint16_t *pc, int8_t *sp)
{
    const char *debug = 
    "******* Debug registradores ******\n"
    "V0 = %X          V6 = %X        VC = %X\n"
    "V1 = %X          V7 = %X        VD = %X\n"
    "V2 = %X          V8 = %X        VE = %X\n"
    "V3 = %X          V9 = %X        VF = %X\n"
    "V4 = %X          VA = %X\n"
    "V5 = %X          VB = %X\n"
    "\n"
    "STK[0] = %04X\n"
    "STK[1] = %04X\n" 
    "STK[2] = %04X\n" 
    "STK[3] = %04X\n"     
    "IR = %04X          PC = %04X      SP = %d\n"
    "*********************************\n";

    printf(debug, 
        reg[0x0], reg[0x6], reg[0xC],
        reg[0x1], reg[0x7], reg[0xD],
        reg[0x2], reg[0x8], reg[0xE],
        reg[0x3], reg[0x9], reg[0xF],
        reg[0x4], reg[0xA],
        reg[0x5], reg[0xB],
        stk[0], stk[1], stk[2], stk[3], *ir, *pc, *sp);
}