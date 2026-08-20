#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "raylib/include/raylib.h"
#include "core.h"

/* SYS addr */
void op_0NNN(void)
{

}

/*  CLS */
void op_00E0(void)
{

}

/*   RET */
void op_00EE(int8_t *sp, uint16_t *pc, uint16_t *stk)
{
    *pc = stk[*sp];
    stk[*sp] = 0;
    (*sp)--;
}

/*  JP addr */
void op_1nnn(uint16_t *pc, uint16_t addr)
{
    *pc = addr;
}

/*  CALL addr */
void op_2nnn(int8_t *sp, uint16_t *stk, uint16_t *pc, uint16_t addr)
{
    (*sp)++;
    stk[*sp] = *pc + 1;
    *pc = addr;
}

/*  SE Vx, byte */
void op_3xkk(uint16_t *pc, const uint8_t *reg, uint8_t value)
{
    *pc += (*reg == value) ?  3 : 1;
}

/*  SNE Vx, byte */
void op_4xkk(uint16_t *pc, uint8_t *reg, uint8_t value)
{
    *pc += (*reg != value) ? 3 : 1;
}

/*  SE Vx, Vy */
void op_5xy0(uint8_t *pc, uint8_t *reg, uint8_t *reg2)
{
    *pc += (*reg == *reg2) ? 2 : 0;
}

/*  LD Vx, byte */
void op_6xkk(uint8_t *reg, uint8_t value)
{
    *reg = value;
}

/*  ADD Vx, byte */
void op_7xkk(uint8_t *reg, uint8_t value)
{
    *reg += value;
}

/*  LD Vx, Vy */
void op_8xy0(uint8_t *reg, uint8_t reg2)
{
    *reg = reg2;
}

/*  OR Vx, Vy */
void op_8xy1(uint8_t *reg, uint8_t *reg2)
{
    *reg |= *reg2;
}

/*  AND Vx, Vy */
void op_8xy2(uint8_t *reg, uint8_t *reg2)
{
    *reg &= *reg2;
}

/*  XOR Vx, Vy */
void op_8xy3(uint8_t *reg, uint8_t *reg2)
{
    *reg ^= *reg2;
}

/*  ADD Vx, Vy */
void op_8xy4(uint8_t *reg, uint8_t *reg2, uint8_t *rflag)
{
    uint16_t result = (uint16_t)*reg + *reg2;
    *rflag = result > 255 ? 1 : 0;
    *reg += *reg2;
}

/*  SUB Vx, Vy */ // ------------- IMPLEMENTAR FLAG
void op_8xy5(uint8_t *reg, uint8_t *reg2, uint8_t *rflag)
{
    *reg -= *reg2;
}

/*  SHR Vx {, Vy} */
void op_8xy6(void)
{

}

/*  SUBN Vx, Vy */
void op_8xy7(void)
{

}

/*  SHL Vx {, Vy} */
void op_8xyE(void)
{

}

/*  SNE Vx, Vy */
void op_9xy0(uint8_t *reg_x, uint8_t *reg_y, uint16_t *pc)
{
    *pc += (*reg_x != *reg_y) ? 2 : 0;
}

/* LD I, addr */
void op_Annn(uint16_t *reg_i, uint16_t addr)
{
    *reg_i = addr;
}

/* JP V0, addr */ // --------------------------------------- Tratar overflow de addr de memória
void op_Bnnn(uint8_t *reg_v0, uint16_t *pc, uint16_t *addr)
{
    *pc = (uint16_t)*reg_v0 + *addr;
}

/* RND Vx, byte */
void op_Cxkk(uint8_t *reg_x, uint8_t kk)
{
    *reg_x = rand() & kk;
}

/* DRW Vx, Vy, nibble */  //----------------------------------------------- Implementar screen
void op_Dxyn(uint8_t regx, uint8_t regy, uint8_t n, uint16_t ir, uint8_t *vram, uint8_t *mem, uint8_t *vf)
{   
    uint8_t *p;

    p = malloc(sizeof(n));

    for(int i = 0; i < n; i++)
    {
        p[i] = mem[ir + i];
    }

    printf("Vx: %X\nVy: %X\nN: %d\nIR: %04X\n", regx, regy, n, ir);

    for(int i = 0; i < n; i++)
    {
        printf("\n");
        for(int j = 7; j >= 0; j--)
            ((p[i] >> j) & 0x01) ? printf("1") : printf("0");
    }

    printf("\n");

    load_sprite(regx, regy, p, n, vram, vf);
 

    free(p);
}

/* SKP Vx */     //------------------------------------------------------ Implementar keyboard
void op_Ex9E(void)
{

}

/* SKNP Vx */   //------------------------------------------------------ Implementar keyboard
void op_ExA1(uint16_t *PC, uint8_t *key, uint8_t *reg)
{
    //*PC += (*reg == *key) ? 3 : 1; 
}

/* LD Vx, DT */
void op_Fx07(uint8_t *reg, uint8_t *dt)
{
    *reg = *dt;
}

/* LD Vx, K*/
void op_Fx0A(void)
{

}

/* LD DT, Vx */
void op_Fx15(uint8_t *dt, uint8_t *reg)
{
    *dt = *reg;
}

/* LD ST, Vx */
void op_Fx18(void)
{

}

/* ADD I, Vx */
void op_Fx1E(uint16_t *reg_i, uint8_t *reg_x)
{
    *reg_i += (uint16_t) *reg_x;
}

/* LD F, Vx */
void op_Fx29(void)
{

}

/* LD B, Vx */
void op_Fx33(void)
{

}

/* LD [I], Vx */
void op_Fx55(uint16_t *reg_f[], uint8_t *MEM[], uint16_t *reg_i, uint8_t reg)
{
    for(int i = 0; i <=  reg; i++)
        *MEM[*reg_i + i] = *reg_f[i];
    
}

/* LD Vx, [I] */
void op_Fx65(uint16_t *reg_f[], uint8_t *MEM[], uint16_t *reg_i, uint8_t reg)
{
    for(int i = 0; i <= reg; i++)
        *reg_f[i] = *MEM[*reg_i + i];
}