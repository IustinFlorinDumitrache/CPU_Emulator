#include <stdio.h>
#include "lc3.h"
#include "loader.h"

// int main()
// {
//     static LC3 vm;
//     lc3_init(&vm);

//     //TESTCASE FOR ADD
//     // vm.mem[0x3000] = 0x1025; // ADD R0, R0, #5
//     // vm.mem[0x3001] = 0x103E; // ADD R0, R0, #-2
//     // vm.mem[0x3002] = 0xF025; // HALT

//     //TESTCASE FOR AND
//     // vm.mem[0x3000] = 0x1027; // ADD R0, R0, #7
//     // vm.mem[0x3001] = 0x5023; // AND R0, R0, #3
//     // vm.mem[0x3002] = 0x5020; // AND R0, R0, #0
//     // vm.mem[0x3003] = 0xF025; // HALT

//     //TESTCASE FOR NOT 
//     // vm.mem[0x3000] = 0x1025; // ADD R0, R0, #5
//     // vm.mem[0x3001] = 0x903F; // NOT R0, R0
//     // vm.mem[0x3002] = 0x1021; // ADD R0, R0, #1
//     // vm.mem[0x3003] = 0xF025; // HALT

//     //TESTCASE FOR BR
//     // vm.mem[0x3000] = 0x1023; // ADD R0, R0, #3
//     // vm.mem[0x3001] = 0x103F; // ADD R0, R0, #-1
//     // vm.mem[0x3002] = 0x03FE; // BRp -2  (sare la x3001)
//     // vm.mem[0x3003] = 0xF025; // HALT

//     //TESTCASE FOR LD ST
//     // vm.mem[0x3000] = 0x2003; // LD R0, x3004
//     // vm.mem[0x3001] = 0x1021; // ADD R0, R0, #1
//     // vm.mem[0x3002] = 0x3002; // ST R0, x3005
//     // vm.mem[0x3003] = 0xF025; // HALT
//     // vm.mem[0x3004] = 10;     // date
//     // vm.mem[0x3005] = 0;      // aici ajunge rezulttul

//     //TESTCASE FOR LEA LDR
//     // vm.mem[0x3000] = 0xE203; // LEA R1, x30045
//     // vm.mem[0x3001] = 0x6040; // LDR R0, R1, #0
//     // vm.mem[0x3002] = 0x6041; // LDR R0, R1, #1
//     // vm.mem[0x3003] = 0xF025; // HALT
//     // vm.mem[0x3004] = 20;     // sir[0]
//     // vm.mem[0x3005] = 30;     // sir[1]

//     //TESTCASE FOR STR
//     // vm.mem[0x3000] = 0xE203; // LEA R1, x3004
//     // vm.mem[0x3001] = 0x6040; // LDR R0, R1, #0
//     // vm.mem[0x3002] = 0x7041; // STR R0, R1, #1
//     // vm.mem[0x3003] = 0xF025; // HALT
//     // vm.mem[0x3004] = 20;     // sir[0]
//     // vm.mem[0x3005] = 30;     // sir[1], trebuie să devină 20

//     //TESTCASE FOR JMP
//     // vm.mem[0x3000] = 0xE202; // LEA R1, x3003
//     // vm.mem[0x3001] = 0xC040; // JMP R1
//     // vm.mem[0x3002] = 0x1025; // ADD R0, R0, #5   <- sărită
//     // vm.mem[0x3003] = 0x1021; // ADD R0, R0, #1   <- aici ajunge
//     // vm.mem[0x3004] = 0xF025; // HALT

//     //TESTCASE FOR JSR
//     // vm.mem[0x3000] = 0x4802; // JSR x3003
//     // vm.mem[0x3001] = 0x1021; // ADD R0, R0, #1   <- aici se întoarce
//     // vm.mem[0x3002] = 0xF025; // HALT
//     // vm.mem[0x3003] = 0x1025; // ADD R0, R0, #5   <- functia
//     // vm.mem[0x3004] = 0xC1C0; // RET

//     //TESTCASE FOR LDI
//     // vm.mem[0x3000] = 0xA003; // LDI R0, x3004
//     // vm.mem[0x3001] = 0x1021; // ADD R0, R0, #1
//     // vm.mem[0x3002] = 0xB001; // STI R0, x3004
//     // vm.mem[0x3003] = 0xF025; // HALT
//     // vm.mem[0x3004] = 0x4000; // biletul
//     // vm.mem[0x4000] = 10;     // valoarea



//     // while (lc3_step(&vm)) {
//     //     printf("PC = x%04X, R0 = %d, R1 = %04X, R7 = %d, COND = %d\n",
//     //            vm.PC, (int16_t)vm.reg[0], vm.reg[1], vm.reg[7], vm.COND);
//     // }
//     // printf("mem[x3004] = %d \n", vm.mem[0x3004]);
//     // printf("mem[x4000] = %d\n", vm.mem[0x4000]);
//     // printf("mem[x3005] = %d \n", vm.mem[0x3005]);
//     // return 0;

//     vm.mem[0x3000] = 0xE002; // LEA R0, x3003
//     vm.mem[0x3001] = 0xF022; // PUTS
//     vm.mem[0x3002] = 0xF025; // HALT

//     const char *text = "Hello World!\n";
//     for(int i = 0; text[i] != '\0'; i++){
//         vm.mem[0x3003 + i] = text[i];
//     }

//     while(lc3_step(&vm)){
//     }





//     // //test data
//     // vm.reg[2] = 4;
//     // vm.reg[4] = 10;

//     // //vm.mem[0x3000] = 0x1025; // ADD R0, R0, #5
//     // //vm.mem[0x3000] = 0x1CA3; // ADD R6, R2, #3
//     // //vm.mem[0x3000] = 0x1C84; // ADD R6, R2, #-2
//     // vm.mem[0x3000] = 0x1CBE; // ADD R6, R2, #-2
//     // uint16_t instr = lc3_fetch(&vm);
//     // printf("instr = x%04X, PC = x%04X\n", instr, vm.PC);

//     // //decode
//     // uint16_t op = (instr >> 12) & 0xF;
//     // uint16_t dr = (instr >> 9) & 0x7;
//     // uint16_t sr1 = (instr >> 6) & 0x7;
//     // uint16_t sr2 = instr & 0x7;
//     // uint16_t bit5 = (instr >> 5) & 0x1;
//     // //uint16_t imm5 = instr & 0x1F;
//     // uint16_t imm5 = sign_extend(instr & 0x1F, 5);

//     // printf("op = %d dr = %d sr1 = %d sr2 = %d imm5 = %d \n", op, dr, sr1, sr2, imm5);

//     // //execute

//     // if(op == 1){
//     //     //ADD
//     //     if(bit5 == 1){
//     //         vm.reg[dr] = vm.reg[sr1] + imm5;
//     //     }else{
//     //         vm.reg[dr] = vm.reg[sr1] + vm.reg[sr2];
//     //     }
//     //     update_flags(&vm, dr);
//     // }

//     // printf("R%d = %d, COND = %d\n", dr, (int16_t)vm.reg[dr], vm.COND);
//     // return 0;
// }



int main(int argc, char** argv){
    if(argc < 2){
        printf("Folosire: %s program.obj\n", argv[0]);
        return 1;
    }

    static LC3 vm;
    lc3_init(&vm);

    if(!lc3_load(&vm, argv[1])){
        printf("Nu se poate citi %s\n", argv[1]);
        return 1;
    }

    while(lc3_step(&vm)){

    }

    return 0;
}



/*
0001  110  010  1  00011
 op   dr   sr1     imm5
ADD   R6   R2       3
*/


/*
op = operation code
dr = destination register
sr1 = source reg 1
sr2 = source reg 2
imm5 = immediate 5 bits number that doesnt come from any regs

op_dr_sr1_sr2(imm5)

*/