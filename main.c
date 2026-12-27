#include <stdio.h>
#include "lc3.h"

int main()
{
    static LC3 vm;
    lc3_init(&vm);
    vm.mem[0x3000] = 0x1025; // ADD R0, R0, #5

    uint16_t instr = lc3_fetch(&vm);
    printf("instr = x%04X, PC = x%04X\n", instr, vm.PC);
    return 0;
}