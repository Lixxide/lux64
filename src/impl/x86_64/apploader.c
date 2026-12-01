#include "vfs.h"
#include "mem.h"
#include "print.h"


int retcode; // mis à jour avec l'interupt 0x83, linux fait pas comme ça mais pas grave

void saveRegs(uint64_t regs[14]) {

    register long long r8 __asm__ ("r8");
    register long long r9 __asm__ ("r9");
    register long long r10 __asm__ ("r10");
    register long long r11 __asm__ ("r11");
    register long long r12 __asm__ ("r12");
    register long long r13 __asm__ ("r13");
    register long long r14 __asm__ ("r14");
    register long long r15 __asm__ ("r15");

    __asm__ ("" :"=a"(regs[0]),"=b"(regs[1]),"=c"(regs[2]),"=d"(regs[3]),"=S"(regs[4]),"=D"(regs[5]),"=r"(r8),"=r"(r9),"=r"(r10),"=r"(r11),"=r"(r12),"=r"(r13),"=r"(r14),"=r"(r15)); 

    // balancer les variables r8-15
    regs[6]=r8;
    regs[7]=r9;
    regs[8]=r10;
    regs[9]=r11;
    regs[10]=r12;
    regs[11]=r13;
    regs[12]=r14;
    regs[13]=r15;

    return;

}

// toujours mieux que le code de Ploukémon
void restoreRegs(uint64_t regs[14]) {

    register long long r8 __asm__ ("r8");
    register long long r9 __asm__ ("r9");
    register long long r10 __asm__ ("r10");
    register long long r11 __asm__ ("r11");
    register long long r12 __asm__ ("r12");
    register long long r13 __asm__ ("r13");
    register long long r14 __asm__ ("r14");
    register long long r15 __asm__ ("r15");

    // balancer les variables r8-15
    r8=regs[6];
    r9=regs[7];
    r10=regs[8];
    r11=regs[9];
    r12=regs[10];
    r13=regs[11];
    r14=regs[12];
    r15=regs[13];

    __asm__ ("" : :"a"(regs[0]),"b"(regs[1]),"c"(regs[2]),"d"(regs[3]),"S"(regs[4]),"D"(regs[5]),"r"(r8),"r"(r9),"r"(r10),"r"(r11),"r"(r12),"r"(r13),"r"(r14),"r"(r15)); 

    return;
}

int launchApp() {
    retcode = 0;
    uint64_t regs[14];
    saveRegs(regs);
    asm volatile("call progBuffer"); 
    print_str("l'appli a pas crash");
    restoreRegs(regs);
    return retcode;
}

// fonction appelée par int 0x83
void modifyRetcode() {
    // le contenu du registre rax -> code de retour
    asm volatile("" : "=a"(retcode));
}

// lance une appli au format binaire (pas PE ou ELF)
int loadApp(char *filename) {
    int count = read(filename, progBuffer, progBufferSize);
    if (count <= 0) {
        print_uint64_dec(0-count);
        print_str("Error reading file.\n");
        return -1;
    }
    return launchApp();
}
