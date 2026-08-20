#include <stdio.h>
#include <stdint.h>
#include "registers.h"
#include "math.h"

//uint8_t MEMORY[4096] = {0};    // 0x00 - 0xFFF
//const uint8_t  VRAM = 0xF00;
//const uint8_t STK  = 0xEA0;    // Cresce para cima


int load_rom(char *rom, uint8_t *mem, uint16_t mem_init)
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
    
    if(ftell(ROM) > 0xCA0) //  0xCA0 = (0xE9F - 0x200) + 1
    {
        fprintf(stderr, "chip-8: ERRO: Arquivo excede o tamanho da RAM virtual.\n");
        return 1;
    }

    rewind(ROM);

    while(fread(&byte, sizeof(byte), 1, ROM) == 1)
    {
        mem[mem_init + idx] = byte;
        idx++;
    }

    fclose(ROM);

    return 0;
}

uint16_t fetch(uint16_t *pc, uint8_t *mem)
{
    uint16_t data = 0;

    // 8 bits mais significativos
    data  = ((mem[*pc] << 8) & 0xFF00);
    (*pc)++;

    // 8 bits menos significativos
    data |= mem[*pc];

    return data;
}

void load_sprite(uint8_t posx, uint8_t posy, uint8_t *sprite, uint8_t size_s, uint8_t * vram, uint8_t *vf)
{
    double x = 0;
    uint8_t y = 0;
    uint8_t addr = 0;
    double shift = modf(((double)posx / 8), &x);

    static uint8_t shadow_x = 0;
    static uint8_t shadow_y = 0;

    shift *= 8;

    for(int i = 0; i < size_s; i++)
    {
        y = (posy+i) * 8;
        addr = (int)x + y;

        if(!shift)
            *vf = (vram[addr] ^= sprite[i]) ? 1 : 0;
        else
        {
            *vf = (vram[addr] ^= (sprite[i] >> (int)shift)) ? 1 : 0;
            *vf = (vram[addr+1] ^= (sprite[i] << (8 - (int)shift))) ? 1 : 0;
        }
    }
    
}