#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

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