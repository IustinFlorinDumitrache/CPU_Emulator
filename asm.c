#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

uint16_t encode_add_imm(int dr, int sr1, int imm5){
    return (0x1 << 12)
        | (dr << 9)
        | (sr1 << 6)
        | (1 << 5)
        | (imm5 & 0x1F);
}

int parse_reg(const char* s){
    if(s[0] =='R' && s[1] >= '0' && s[1] <= '7' && s[2] =='\0'){
        return s[1]- '0';
    }
    return -1;
}

int parse_imm(const char* s){
    return atoi(s + 1);
}

uint16_t encode_add_reg(int dr, int sr1, int sr2){
    return (0x1 << 12)
        | (dr << 9)
        | (sr1 << 6)
        | sr2;
}

uint16_t encode_op_imm(int op, int dr, int sr1, int imm5){
    return (op << 12) | (dr << 9) | (sr1 << 6) | (1 << 5) | (imm5 & 0x1F);
}

uint16_t encode_op_reg(int op, int dr, int sr1, int sr2){
    return (op << 12) | (dr << 9) | (sr1 << 6) | sr2;
}

int assemble_line(char* line, uint16_t* cod){
    char* c = strchr(line, ';');
    if(c) *c = '\0';

    char* tok[8];
    int n = 0;
    char* t = strtok(line, " ,\t\r\n");
    while(t && n < 8){
        tok[n++] = t;
        t = strtok(NULL, " ,\t\r\n");
    }
    if(n == 0) return 0;

    int e_add = strcmp(tok[0], "ADD") == 0;
    int e_and = strcmp(tok[0],"AND") == 0;

    if((e_add || e_and) && n == 4){
        int op = e_add ? 0x1: 0x5;
        int dr = parse_reg(tok[1]);
        int sr1 = parse_reg(tok[2]);
        int sr2 = parse_reg(tok[3]);
        if(dr < 0 || sr1 < 0){return -1;}

        if(sr2 >= 0){
            *cod = encode_op_reg(op, dr, sr1, sr2);
        }else{
            *cod = encode_op_imm(op, dr, sr1, parse_imm(tok[3]));
        }
        return 1;
    }

    if(strcmp(tok[0], "NOT") == 0 && n == 3){
        int dr = parse_reg(tok[1]);
        int sr1 = parse_reg(tok[2]);
        if(dr < 0 || sr1 < 0)return -1;

        *cod = (0x9 << 12) | (dr << 9) | (sr1 << 6) | 0x3F;
        return 1;
    }

    if(strcmp(tok[0], "OUT") == 0){  *cod = 0xF021; return 1; }
    if(strcmp(tok[0], "HALT") == 0){ *cod = 0xF025; return 1; }
    return -1;
}

void write_word(FILE* f, uint16_t w){
    fputc(w >> 8, f);
    fputc(w & 0xFF, f);
}




int main(int argc, char** argv){
    if(argc < 3){
        printf("Folosire: %s program.asm program.obj\n", argv[0]);
        return 1;
    }
    FILE* in = fopen(argv[1],"r");
    if(!in){
        printf("Nu se poate citi %s\n", argv[1]);
        return 1;
    }
    FILE* out = fopen(argv[2], "wb");
    if(!out){
        printf("Nu se poate scrie %s\n", argv[2]);
        fclose(in);
        return 1;
    }

    write_word(out, 0x3000); //adresa de start

    char line[256];
    int nr = 0, err = 0;
    while(fgets(line, sizeof(line), in)){
        uint16_t cod;
        nr++;
        int r = assemble_line(line, &cod);
        if(r == 1)
            write_word(out, cod);
        if(r == -1){
            printf("Err la linia %d\n", nr); 
            err++;
        }


        
    }
        fclose(in);
        fclose(out);
    return err ? 1 : 0;
 
    
}