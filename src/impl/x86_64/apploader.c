#include "vfs.h"
#include "mem.h"
#include "print.h"

extern void display_stack();

int launchApp() {
    void (*prog)(void);
    display_stack();
    prog = (void (*)(void))progBuffer;
    prog();
    display_stack();
    return 0;
}

// lance une appli au format binaire (pas PE ou ELF)
int loadApp(char *filename) {
    display_stack();
    int count = read(filename, progBuffer, progBufferSize);
    display_stack();
    if (count <= 0) {
        print_uint64_dec(0-count);
        print_str("Error reading file.\n");
        return -1;
    }
    return launchApp();
}
