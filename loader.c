#include <stdio.h>
#include "loader.h"

int lc3_load(LC3* vm, const char* path){
    FILE* f = fopen(path, "rb");
    if(!f){
        return 0;
    }

    int hi = fgetc(f);
    int lo = fgetc(f);
    if(hi == EOF || lo == EOF){
        fclose(f);
        return 0;
    }

    uint16_t addr = (hi << 8) | lo;

    while((hi = fgetc(f)) != EOF && (lo = fgetc(f)) != EOF){
        vm->mem[addr++] = (hi << 8) | lo;
    }
    fclose(f);
    return 1;
}