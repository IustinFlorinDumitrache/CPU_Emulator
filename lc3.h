#ifndef LC3_H
#define LC3_H

#include <stdint.h>

#define MEM_SIZE 65536

enum{
    FLAG_P = 1, // 001
    FLAG_Z = 2, // 010
    FLAG_N = 4, // 100
};

typedef struct{
    uint16_t mem[MEM_SIZE]; // mem x 16b
    uint16_t reg[8]; // R0 - R7
    uint16_t PC; 
    uint16_t COND; // conditii <- diferite flag uri
}LC3;

//PC program counter 16b -> tine o adresa de la 0x0000 la 0xFFFF

//FUNC DEF

void lc3_init(LC3 *vm);
uint16_t lc3_fetch(LC3 *vm);
uint16_t sign_extend(uint16_t x, int bits);
void update_flags(LC3* vm, uint16_t r);
int lc3_step(LC3* vm);

#endif