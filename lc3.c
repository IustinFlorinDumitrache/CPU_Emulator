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