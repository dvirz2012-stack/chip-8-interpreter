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
    }
}