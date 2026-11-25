#include "dev.h"

/* 
fonction appelée par l'int 0x81
AX = numéro du flux (16bits)
DL = valeur à envoyer dans le flux (8bits)
*/
void streamWrite() {
    uint64_t rax;
    uint8_t val;
    asm volatile("" : "=a"(rax), "=d"(val));
    WRITE_CHAR(streams[rax], &val);
}

/* 
fonction appelée par l'int 0x82
AX = numéro du flux (16bits)
DL = valeur lue dans le flux (8bits)
*/
void streamRead() {
    uint64_t rax;
    uint8_t val;
    __asm__("" : "=a"(rax));
    READ_CHAR(streams[rax], &val);
    asm volatile("mov %%rdi, %0" : :"r"((uint64_t)val) :"rdi");
}