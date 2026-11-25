#include "vfs.h"
#include "mem.h"
#include "print.h"


int retcode; // mis à jour avec l'interupt 0x83, linux fait pas comme ça mais pas grave

extern void saveRegs();
extern void restoreRegs();
int launchApp() {
    retcode = 0;
    //saveRegs();
    asm volatile("call progBuffer"); 
    //restoreRegs();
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
        print_str("Error reading file.\n");
        return -1;
    }
    return launchApp();
}
