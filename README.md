This is going to be a simple CPU emulator written in C.
I will be trying to emulate the Little Computer 3 (or similar with a few modifs) Architecture. And maybe I will try writing a simple assembler later on...

I asked Claude to write a program for the LC3 CPU that draws a Sierpinski Triangle!
The assembler is now implemented* !!

![Triunghiul lui Sierpinski pe LC-3](sierpinski_demo.png)
[More about the LC3 Arch](https://en.wikipedia.org/wiki/Little_Computer_3)



Adauga un asamblor in doua treceri, care traduce fisiere `.asm` in `.obj` pentru emulator.

## Ce suporta
- Calcul: `ADD`, `AND`, `NOT`
- Salturi: `BR` (toate variantele), `JMP`, `JSR`, `RET`
- Memorie: `LD`, `ST`, `LDI`, `STI`, `LEA`, `LDR`, `STR`
- Intrare/iesire: `GETC`, `OUT`, `PUTS`, `HALT`
- Etichete, comentarii si `.FILL`
- Erori cu numarul liniei

## Cum se ruleaza
```bash
gcc -std=c11 -Wall -Wextra asm.c -o asm
gcc -std=c11 -Wall -Wextra main.c lc3.c loader.c -o main
./asm func.asm func.obj && ./main func.obj
```

## Testat cu
- `abc.asm`: bucla cu eticheta, afiseaza `ABCDE`
- `mem.asm`: citire din memorie, afiseaza `A`
- `func.asm`: pointeri si apeluri de functii, afiseaza `ABC`

## Limitari
- Programele incep mereu la `x3000`
- Lipsesc `.ORIG`, `.STRINGZ`, `.BLKW`, `.END` si `JSRR`
- Valorile prea mari pentru `imm5` nu dau eroare


Adds a two-pass assembler that translates `.asm` files into `.obj` files for the emulator.

## Supported
- Arithmetic and logic: `ADD`, `AND`, `NOT`
- Control flow: `BR` (all variants), `JMP`, `JSR`, `RET`
- Memory: `LD`, `ST`, `LDI`, `STI`, `LEA`, `LDR`, `STR`
- I/O: `GETC`, `OUT`, `PUTS`, `HALT`
- Labels, comments and `.FILL`
- Errors reported with line numbers

## Usage
```bash
gcc -std=c11 -Wall -Wextra asm.c -o asm
gcc -std=c11 -Wall -Wextra main.c lc3.c loader.c -o main
./asm func.asm func.obj && ./main func.obj
```

## Tested with
- `abc.asm`: loop with a label, prints `ABCDE`
- `mem.asm`: reads from memory, prints `A`
- `func.asm`: pointers and function calls, prints `ABC`

## Limitations
- Programs always start at `x3000`
- `.ORIG`, `.STRINGZ`, `.BLKW`, `.END` and `JSRR` are not supported yet
- Values too large for `imm5` are not reported as errors
