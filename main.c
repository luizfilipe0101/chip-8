/****-- CHIP-8_INTERPRETER --****
By:   Luiz Filipe 
date: 12/08/2026
*********-- MEMORY MAP --********

0x600 - 0FFF    ----> Program    [ETI]
 ---  -  ---
0x200 - 0xFFF   ----> Program    [Standard]
0x000 - 0x1FF   ----> Reserved   [Interpretor]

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


int main(int argc, char **argv)
{    

    uint16_t data = 0;

    load_rom(argv[1]);

    data = fetch();

    decode(data);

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
    data |= MEM[PC+1];

    printf("OPCODE: %X\n", data);
    return data;
}

