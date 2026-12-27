#include <string.h>
#include "lc3.h"

void lc3_init(LC3 *vm){
    memset(vm, 0, sizeof(*vm));
    vm->PC = 0x3000;
    vm->COND = FLAG_Z;
}

uint16_t lc3_fetch(LC3 *vm){
    return vm->mem[vm->PC++];
}

uint16_t sign_extend(uint16_t x, int bits){
    if((x >> (bits - 1)) & 0x1){
        x |= (0xFFFF << bits);
    }
    return x;
}

void update_flags(LC3* vm, uint16_t r){
    uint16_t val = vm->reg[r];

    if(val == 0){
        vm->COND = FLAG_Z;
    }else if(val >>15){
        vm->COND = FLAG_N;
    }else{
        vm->COND = FLAG_P;
    }
}