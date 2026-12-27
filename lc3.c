#include <string.h>
#include <stdio.h>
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

int lc3_step(LC3* vm){
    uint16_t instr = lc3_fetch(vm);
    uint16_t op = (instr >> 12) & 0xF;

    switch(op){
        case 0x1:{
            //ADD
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t sr1 = (instr >> 6) & 0x7;
            uint16_t bit5 = (instr >> 5) & 0x1;

            if(bit5){
                vm->reg[dr] = vm->reg[sr1] + sign_extend(instr & 0x1F, 5);
            }else{
                vm->reg[dr] = vm->reg[sr1] + vm->reg[instr & 0x7];
            }
            update_flags(vm, dr);
            return 1;
        }
        case 0x5:{
            //AND
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t sr1 = (instr >> 6) & 0x7;
            uint16_t bit5 = (instr >> 5) & 0x1;

            if(bit5){
                vm->reg[dr] = vm->reg[sr1] & sign_extend(instr & 0x1F, 5);
            }else{
                vm->reg[dr] = vm->reg[sr1] & vm->reg[instr & 0x7];
            }
            update_flags(vm, dr);
            return 1;
        }
        case 0x9:{
            //NOT
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t sr1 = (instr >> 6) & 0x7;

            vm->reg[dr] = ~vm->reg[sr1];
            update_flags(vm, dr);
            return 1;
        }
        case 0x0:{
            //BR
            uint16_t nzp = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);

            if(nzp & vm->COND){
                vm->PC = vm->PC + offset;
            }
            return 1;
        }
        case 0x2:{
            //LD
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);
            uint16_t addr = vm->PC + offset;

            vm->reg[dr] = vm->mem[addr];
            update_flags(vm, dr);
            return 1;
        }
        case 0x3:{
            //ST
            uint16_t sr = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);
            uint16_t addr = vm->PC + offset;

            vm->mem[addr] = vm->reg[sr];
            return 1;
        }
        case 0xE:{
            //LEA
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);

            vm->reg[dr] = vm->PC + offset;
            update_flags(vm, dr);
            return 1;
        }
        case 0x6:{
            //LDR
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t baza = (instr >> 6) & 0x7;
            uint16_t offset = sign_extend(instr & 0x3F, 6);

            vm->reg[dr] = vm->mem[(uint16_t)(vm->reg[baza] + offset)];
            update_flags(vm, dr);
            return 1;
        }
        case 0x7:{
            //STR
            uint16_t sr = (instr >> 9) & 0x7;
            uint16_t baza = (instr >> 6) & 0x7;
            uint16_t offset = sign_extend(instr & 0x3F, 6);

            vm->mem[(uint16_t)(vm->reg[baza] + offset)] = vm->reg[sr]; 
            return 1;
        }
        case 0xC:{
            //JMP
            uint16_t baza = (instr >> 6) & 0x7;
            vm->PC = vm->reg[baza];

            return 1;
        }
        case 0x4:{
            //JSR
            uint16_t bit11 = (instr >> 11) & 0x1;
            uint16_t intoarcere = vm->PC;

            if(bit11){
                vm->PC = vm->PC + sign_extend(instr & 0x7FF, 11);
            }else{
                uint16_t baza = (instr >> 6) & 0x7;
                vm->PC = vm->reg[baza];
            }
            vm->reg[7] = intoarcere;
            return 1;
        }
        case 0xA:{
            //LDI
            uint16_t dr = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);
            uint16_t addr = vm->PC + offset;

            vm->reg[dr] = vm->mem[vm->mem[addr]];
            update_flags(vm, dr);
            return 1;
        }
        case 0xB:{
            uint16_t sr = (instr >> 9) & 0x7;
            uint16_t offset = sign_extend(instr & 0x1FF, 9);
            uint16_t addr = vm->PC + offset;

            vm->mem[vm->mem[addr]] = vm->reg[sr];
            return 1;
        }
        case 0xF:{
            //TRAP
            vm->reg[7] = vm->PC;

            switch(instr & 0xFF){
                case 0x20:{ //GETC citeste caracter
                    vm->reg[0] = (uint16_t)getchar();
                    return 1;
                }
                case 0x21:{
                    //OUT
                    putchar(vm->reg[0] & 0xFF);
                    fflush(stdout);
                    return 1;
                }
                case 0x22:{
                    //PUTS
                    uint16_t addr = vm->reg[0];
                    while(vm->mem[addr]){
                        putchar(vm->mem[addr] & 0xFF);
                        addr++;
                    }
                    fflush(stdout);
                    return 1;
                }
                case 0x25:{
                    //HALT
                    return 0;
                }
                default:
                    printf("TRAP NECUNOSCUT: x%02X\n", instr & 0xFF);
                    return 0;
            }
        }
            
        default:
            return 0;
    }
}


/*

1111 1111 1111 1111

*/