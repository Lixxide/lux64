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
    int count = read(filename, progBuffer, progBufferSize);
    if (count <= 0) {
        print_uint64_dec(0-count);
        print_str("Error reading file.\n");
        return -1;
    }

    /* for (int i = 0; i < count; i++) {
        if (i%16 == 0) {
            print_char(10);
            print_uint64_hex((uint64_t)((uint8_t *)progBuffer + i));
            print_str(" : ");
        }
		print_uint64_hex(((uint8_t *)progBuffer)[i]);
        print_char(' ');
	} */

    int code = launchApp();
    return code;
}
