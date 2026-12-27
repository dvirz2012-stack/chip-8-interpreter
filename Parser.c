#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include "decoder.h"

int load_rom(const char *path, uint8_t *memory)
{
    FILE *fptr = fopen(path, "rb");

    if (fptr == NULL) 
    {
        return -1;
    }

    size_t bytes_read = fread(memory + 0x200, sizeof(uint8_t),3584, fptr);
    fclose(fptr);
    
    return (int)bytes_read;
}

void dispatch(uint16_t opcode, struct CpuState *cpu) {
    switch (opcode & 0xF000) {
        case 0x0000:
            switch (opcode) {
                case 0x00E0:
                    op_00E0(cpu);
                    break;
                case 0x00EE:
                    op_00EE(cpu);
                    break;
            }
            break;
        case 0x1000:
            op_1nnn(opcode, cpu);
            break;
        case 0x2000:
            op_2nnn(opcode, cpu);
            break;
        case 0x3000:
            op_3xkk(opcode, cpu);
            break;
        case 0x4000:
            op_4xkk(opcode, cpu);
            break;
        case 0x6000:
            op_6xkk(opcode, cpu);
            break;
        case 0x7000:
            op_7xkk(opcode, cpu);
            break;
        case 0xC000:
            op_Cxkk(opcode, cpu);
            break;
        case 0x5000:
            op_5xy0(opcode, cpu);
            break;
        case 0x8000:
            switch (opcode & 0x000F) {
                case 0x0: 
                    op_8xy0(opcode, cpu);
                    break;
                case 0x1:
                    op_8xy1(opcode, cpu);
                    break;
                case 0x2:
                    op_8xy2(opcode, cpu);
                    break;
                case 0x3:
                    op_8xy3(opcode, cpu);
                    break;
                case 0x4:
                    op_8xy4(opcode, cpu);
                    break;
                case 0x5:
                    op_8xy5(opcode, cpu);
                    break;
                case 0x6:
                    op_8xy6(opcode, cpu);
                    break;
                case 0x7:
                    op_8xy7(opcode, cpu);
                    break;
                case 0xE:
                    op_8xyE(opcode, cpu);
                    break;        
            }
            break;
        case 0x9000:
            op_9xy0(opcode, cpu);
            break;
        case 0xA000:
            op_Annn(opcode, cpu);
            break;
        case 0xB000:
            op_Bnnn(opcode, cpu);
            break;
        case 0xD000:
            op_Dxyn(opcode, cpu);
            break;
        case 0xE000:
            switch (opcode & 0x00FF) {
                case 0x9E:
                    op_Ex9E(opcode, cpu);
                    break;
                case 0xA1:
                    op_ExA1(opcode, cpu);
                    break;
            }
            break;
        case 0xF000:
            switch (opcode & 0x00FF) {
                case 0x07:
                    op_Fx07(opcode, cpu);
                    break;
                case 0x0A:
                    op_Fx0A(opcode, cpu);
                    break;
                case 0x15:
                    op_Fx15(opcode, cpu);
                    break;
                case 0x18:
                    op_Fx18(opcode, cpu);
                    break;
                case 0x1E:
                    op_Fx1E(opcode, cpu);
                    break;
                case 0x29:
                    op_Fx29(opcode, cpu);
                    break;
                case 0x33:
                    op_Fx33(opcode, cpu);
                    break;
                case 0x55:
                    op_Fx55(opcode, cpu);
                    break;
                case 0x65:
                    op_Fx65(opcode, cpu);
                    break;
            }
    }
}