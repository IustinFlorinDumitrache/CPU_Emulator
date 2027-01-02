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

typedef struct{
    char nume[32];
    uint16_t addr;
}Eticheta;

Eticheta etichete[256];
int nr_etichete = 0;

// verifica daca s este eticheta

int is_op(const char* s){
    const char* ops[] = {"ADD", "AND", "NOT", "OUT", "HALT", "BR", "BRn", "BRz",
        "BRp", "BRnz", "BRnp", "BRzp", "BRnzp",
        "LD", "ST", "LDI", "STI", "LEA", ".FILL", "LDR", "STR", "JMP", "RET", "JSR", "GETC", "PUTS"};

    int nr = sizeof(ops) / sizeof(ops[0]);

    for(int i = 0;i < nr; i++){
        if(strcmp(s, ops[i]) == 0)return 1;
    }
    return 0;
}

int tokenize(char* line, char** tok){
    char* c = strchr(line, ';');
    if(c) *c = '\0';

    int n = 0;
    char* t = strtok(line, " ,\t\r\n");

    while(t && n < 8){
        tok[n++] = t;
        t = strtok(NULL, " ,\t\r\n");
    }
    return n;
}

void pass1(FILE* in){
    char line[256];
    uint16_t addr = 0x3000;

    while(fgets(line, sizeof(line),in)){
        char* tok[8];
        int n = tokenize(line, tok);
        if(n == 0) continue;

        int start = 0;
        if(!is_op(tok[0])){
            if(nr_etichete < 256){
                Eticheta* e = &etichete[nr_etichete++];
                snprintf(e -> nume, sizeof(e -> nume), "%s", tok[0]);
                e->addr = addr;
            }
            start = 1;
        }
        if(n > start) addr++;
    }
}

int find_label(const char* nume){
    for(int i = 0 ;i < nr_etichete; i++){
        if(strcmp(etichete[i].nume, nume) == 0)
            return etichete[i].addr;
    }
    return -1;
}

int parse_num(const char* s){
    if(s[0] == '#') return atoi(s + 1);
    if(s[0] == 'x') return (int)strtol(s + 1, NULL, 16);
    return atoi(s);
}

int assemble_line(char* line, uint16_t addr, uint16_t* cod){
    char* buf[8];
    char** tok = buf;
    int n = tokenize(line, tok);
    if(n == 0) return 0;

    if(!is_op(tok[0])){              
        tok++;
        n--;
        if(n == 0) return 0;
        if(!is_op(tok[0])) return -1;
    }
    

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
    if(strncmp(tok[0], "BR", 2) == 0 && n == 2){
        int nzp = 0;
        if(strchr(tok[0], 'n')) nzp |= 4;
        if(strchr(tok[0], 'z')) nzp |= 2;
        if(strchr(tok[0], 'p')) nzp |= 1;
        if(nzp == 0) nzp = 7;        // BR simplu sare mereu

        int tinta = find_label(tok[1]);
        if(tinta < 0) return -1;     // eticheta nu există

        int offset = tinta - (addr + 1);
        if(offset < -256 || offset > 255) return -1;

        *cod = (nzp << 9) | (offset & 0x1FF);
        return 1;
    }
    int mem_op = -1;
    if(strcmp(tok[0], "LD") == 0) mem_op = 0x2;
    if(strcmp(tok[0], "ST") == 0) mem_op = 0x3;
    if(strcmp(tok[0], "LDI") == 0) mem_op = 0xA;
    if(strcmp(tok[0], "STI") == 0) mem_op = 0xB;
    if(strcmp(tok[0], "LEA") == 0) mem_op = 0xE;

    if(mem_op >= 0 && n == 3){
        int reg = parse_reg(tok[1]);
        int tinta = find_label(tok[2]);
        if(reg < 0 || tinta < 0) return -1;

        int offset = tinta - (addr + 1);
        if(offset < -256 || offset > 255) return -1;

        *cod = (mem_op << 12) | (reg << 9) | (offset & 0x1FF);
        return 1;
    }
    if(strcmp(tok[0], ".FILL") == 0 && n == 2){
        *cod = parse_num(tok[1]);
        return 1;
    }

    int e_ldr = strcmp(tok[0], "LDR") == 0;
    int e_str = strcmp(tok[0], "STR") == 0;
    // LDR R0, R1, #2
    if((e_ldr || e_str) && n == 4){
        int op = e_ldr ? 0x6:0x7;
        int reg = parse_reg(tok[1]);
        int baza = parse_reg(tok[2]);
        int offset = parse_num(tok[3]);
        if(reg < 0 || baza < 0) return -1;
        if(offset < -32 || offset > 31) return -1;

        *cod = (op << 12) | (reg << 9) | (baza << 6) | (offset & 0x3F);
        return 1;
    }
    //JMP R1
    if(strcmp(tok[0], "JMP") == 0 && n == 2){
        int baza = parse_reg(tok[1]);
        if(baza < 0) return -1;

        *cod = (0xC << 12) | (baza << 6);
        return 1;
    }
    //JSR func
    if(strcmp(tok[0], "JSR") == 0 && n == 2){
        int tinta = find_label(tok[1]);
        if(tinta < 0) return -1;
        int offset = tinta - (addr + 1);
        if(offset < -1024 || offset > 1023) return -1;

        *cod = (0x4 << 12) | (1 << 11) | (offset & 0x7FF);
        return 1;
    }

    if(strcmp(tok[0], "RET") == 0){  *cod = 0xC1C0; return 1; }
    if(strcmp(tok[0], "GETC") == 0){ *cod = 0xF020; return 1; }
    if(strcmp(tok[0], "PUTS") == 0){ *cod = 0xF022; return 1; }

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
    FILE* in = fopen(argv[1], "r");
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

    // trecerea 1: afla adresele etichetelor
    pass1(in);
    rewind(in);
    for(int i = 0; i < nr_etichete; i++){
        printf("%s = x%04X\n", etichete[i].nume, etichete[i].addr);
    }

    // trecerea 2: genereaza codul
    write_word(out, 0x3000); // adresa de start

    char line[256];
    int nr = 0, err = 0;
    uint16_t addr = 0x3000;
    while(fgets(line, sizeof(line), in)){
        uint16_t cod;
        nr++;
        int r = assemble_line(line, addr, &cod);
        if(r == 1){
            write_word(out, cod);
            addr++;
        }
        if(r == -1){
            printf("Err la linia %d\n", nr);
            err++;
        }
    }

    fclose(in);
    fclose(out);
    return err ? 1 : 0;
}