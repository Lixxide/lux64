#include "x86_64/io.h"
#include "print.h"
# include "dev.h"
#include "sb16.h"

int sb16_resetDSP() {
    outb(SB16_RESET_PORT, 1);

    // No wait function, waste time
    int aaaaaa = 0;
    for (int aaa = 0; aaa<54776; aaa++) {
        aaaaaa = (aaaaaa + 1) % 849;
    }

    outb(SB16_RESET_PORT, 0);

    if (inb(SB16_READ_PORT) != 0xAA ) {
        print_str("DSP reset failed\n");
        return 0;
    }
    return 1;
}

void sb16_setupIRQ() {
    outb(SB16_MIXR_PORT, 0x80);
    outb(SB16_MIXR_PORT, 2); // IRQ5
}

int sb16_setup(dev_t *d) {
    if (!sb16_resetDSP()) return 0;
    sb16_setupIRQ();

    d->type = DEV_TYPE_BLOCK;
    d->permissions = DEV_PERM_W;
    d->id = 0;
    char *str = "sb16";
    for (int i = 0; i < 12; i++) {
        d->name[i] = str[i];
    }

    // d->read_func = read_keyboard;
    return 1;
    
}

uint16_t *sb16_audioBuffer;
int sb16_audioBufferLen;

void sb16_write(uint8_t *buf, int len) {
    sb16_audioBuffer = (uint16_t *)buf;
    sb16_audioBufferLen = len/2;
    // DMA
    // turn sound on
    
}

#define MIN(a,b) \
   ({ __typeof__ (a) _a = (a); \
       __typeof__ (b) _b = (b); \
     _a < _b ? _a : _b; })


void IRQ5_handler() {
    if (sb16_audioBufferLen) {
        int size = MIN(sb16_audioBufferLen, 0x0FFF) - 1;
        sb16_audioBufferLen -= size;
    } else {
        // end
    }
}