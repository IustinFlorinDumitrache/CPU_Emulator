#include <stdio.h>
#include <stdint.h>
#include <string.h>

uint16_t encode_add_imm(int dr, int sr1, int imm5){
    return (0x1 << 12)
        | (dr << 9)
        | (sr1 << 6)
        | (1 << 5)
        | (imm5 & 0x1F);
}

int main(){
    char line = "ADD R1, R2, R3 ;a useless comment";

    // filters out the comment 
    char* c = strchr(line, ';');
    if(c){
        *c = '\0';
    }

    //creating the tokens from the parsed line
}