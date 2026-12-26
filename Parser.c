#include<stdio.h>
#include<stdlib.h>

char *parse(int argc, char *argv[])
{
    FILE *fptr;
    char *buf[3'584];

    fptr = fopen(argv[1], "rb");

    if (fptr == NULL) 
    {
        return NULL;
    }

    fread(buf, sizeof(int),3'584, fptr);

    return buf;
}