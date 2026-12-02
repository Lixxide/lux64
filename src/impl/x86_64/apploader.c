#include "vfs.h"
#include "mem.h"
#include "print.h"

int launchApp() {
    retcode = 0;
    void (*prog)(void);
    prog = (void (*)(void))progBuffer;
    prog();
    return retcode;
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
