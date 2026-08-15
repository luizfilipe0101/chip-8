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


#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "registers.h"
#include "decoder.h"

uint8_t  MEM[0x1000]  = {0};

int load_rom(char *rom);
uint16_t fetch(void);

void debug(void);

int main(int argc, char **argv)
{    
    reg_file[0] = 0xFF;
    uint16_t data = 0;
    load_rom(argv[1]);
    uint8_t run = 0;

    printf("argc = %d\n", argc);
    
    while (!run)
    {
        data = fetch();
        run = decode(data);
        debug();
    }

    return 0;
}

int load_rom(char *rom)
{
    unsigned char byte;
    int idx = 0;

    FILE *ROM;

    ROM = fopen(rom, "rb");

    if (ROM == NULL)
    {
        fprintf(stderr, "chip-8: ERRO: passe uma ROM como parametro.\n");
        return 1;

    }

    fseek(ROM, 0, SEEK_END);
    
    if(ftell(ROM) > (0x1FFF - idx))
    {
        fprintf(stderr, "chip-8: ERRO: Arquivo excede o tamanho da RAM virtual.\n");
        return 1;
    }

    rewind(ROM);

    while(fread(&byte, sizeof(byte), 1, ROM) == 1)
    {
        MEM[PC + idx] = byte;
        idx++;
    }

    fclose(ROM);

    return 0;
}

uint16_t fetch(void)
{
    uint16_t data = 0;

    data  = ((MEM[PC] << 8) & 0xFF00);
    PC++;
    data |= MEM[PC];

    return data;
}


void debug(void)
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
    "STK[0] = %X\n"
    "STK[1] = %X\n" 
    "STK[2] = %X\n" 
    "STK[3] = %X\n"     
    "IR = %X          PC = %X      SP = %d\n"
    "*********************************\n";

    printf(debug, 
        reg_file[0x0], reg_file[0x6], reg_file[0xC],
        reg_file[0x1], reg_file[0x7], reg_file[0xD],
        reg_file[0x2], reg_file[0x8], reg_file[0xE],
        reg_file[0x3], reg_file[0x9], reg_file[0xF],
        reg_file[0x4], reg_file[0xA],
        reg_file[0x5], reg_file[0xB],
        STK[0], STK[1], STK[2], STK[3], IR, PC, SP);
}
