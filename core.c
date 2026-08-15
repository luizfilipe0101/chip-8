#include <stdio.h>
#include <stdint.h>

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
    
    if(ftell(ROM) > (0x1FFF - idx))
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
