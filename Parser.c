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
    switch (opcode) {
        case 0x00E0:
            op_00E0(cpu);
            break;
        case 0x00EE:
            op_00EE(cpu);
            break;
    }
}