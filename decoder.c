#include <stdio.h>
#include <stdint.h>
#include "opcodes.h"
#include "registers.h"
#include "input.h"

int decode(uint16_t data)
{
    
    printf("OPCODE = %04X\n", data);
    uint8_t code  = (data >> 12);

    if (!data)
        return 1;

    if(data == 0x00EE)
    {
        op_00EE(&SP, &PC, &STK[0]);
        return 0;
    }else if (data == 0x00E0)
    {
        op_00E0();
    }
    

    switch (code)
    {
    case 0x0:
        
        break;

    case 0x1:
        op_1nnn(&PC, (data & 0x0FFF));
        return 0;

    case 0x2:
        op_2nnn(&SP, STK, &PC, (data & 0x0FFF));
        return 0;

    case 0x3:
        uint8_t x = ((data >> 8) & 0xF);
        uint8_t kk = data & 0xFF;
        op_3xkk(&PC, &reg_file[x], kk);
        return 0;

    case 0x4:
        op_4xkk(&PC, &reg_file[((data >> 8) & 0xF)], (data & 0xFF));
        return 0;
    
    case 0x5:
        return 1;
        break;
    
    case 0x6:
        printf("KK = %04X\n", ((data >> 8) & 0xF));
        op_6xkk(&reg_file[((data >> 8) & 0xF)], (data & 0x00FF));
        break;

    case 0x7:
        {
        uint8_t op1 = ((data >> 8) & 0xF); // Vx
        printf("x de 7xkk = %d\n", op1);
        uint8_t op2 = data & 0x00FF;       // Byte
        op_7xkk(&reg_file[op1], op2);
        }
        break;

    case 0x8:
        op_8xy0(&reg_file[(data & 0xF00)], reg_file[(data & 0x0F0)]);
        break;

    case 0x9:
        return 1;
        break;

    case 0xA:
        {
        uint16_t addr = data & 0x0FFF;
        op_Annn(&IR, addr);
        }
        break;

    case 0xB:
        return 1;
        break;

    case 0xC:
        op_Cxkk(&reg_file[((data >> 8) & 0xF)], (data & 0xFF));
        break;

    case 0xD:
        uint8_t v_x = ((data >> 8) & 0x0F);
        uint8_t v_y = ((data >> 4) & 0x0F);
        uint8_t n  = (data & 0x0F);

        op_Dxyn(reg_file[v_x],reg_file[v_y], n, IR, VRAM, MEM, &reg_file[15]);
        break;

    case 0xE:
        op_ExA1(&PC, &keyboad[0], &reg_file[((data >> 8) & 0xF)]);
        break;
        //return 0;
        
    case 0xF:
        uint8_t vx = ((data >> 8) & 0xF);
        switch ((data & 0xFF))
        {
            case 0x07:
            op_Fx07(&reg_file[vx], &DT);
            break;

        case 0x15:
            op_Fx15(&DT, &reg_file[vx]);
            break;

        case 0x1E:
            op_Fx1E(&IR, &reg_file[vx]);
            break;
        
        default:
            return 1;
        }
        break;   
            
    }

    PC++;

    return 0;

}