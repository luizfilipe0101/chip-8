/****-- CHIP-8_INTERPRETER --****
By:   Luiz Filipe 
date: 12/08/2026
*********-- MEMORY MAP --********

0x600 - 0FFF    ----> Program    [ETI]
 ---  -  ---
0x200 - 0xFFF   ----> Program    [Standard]
0x000 - 0x1FF   ----> Reserved   [Interpretor]

*******-- KEYBOARD MAP --******




*******-- REGISTERS MAP --******

V0 to VF -- 16 bits

V0
V1
V2
V3
V4
V5
V6
V7
V8
V9
VA
VB
VC
VD
VE
VF    ----    [Flag-reg]

IR    ----    [Memory Address  - 16 bits]
SP    ----    [Stack pointer   -  8 bits]
PC    ----    [Program counter - 16 bits]

********************************/


#include "registers.h"
#include "decoder.h"
#include "core.h"
#include "debug.h"

uint8_t  MEM[0x1000]  = {0};
const uint16_t MEM_INIT = 0x200;

int main(int argc, char **argv)
{    
    
    uint16_t data = 0;
    uint8_t run = 0;

    if(!load_rom(argv[1],MEM, MEM_INIT))
    {
        while (!run)
        {
            data = fetch(&PC, MEM);
            run = decode(data);
            debug(reg_file, STK, &IR, &PC, &SP);
        }
    }else
        return 1;

    return 0;
}
