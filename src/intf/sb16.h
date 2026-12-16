#include "x86_64/io.h"
#include "dev.h"

#define SB16_IRQ_LINE       0x05
#define SB16_BASE_PORT      0x220
#define SB16_MIXR_PORT      0x224
#define SB16_RESET_PORT     0x226
#define SB16_READ_PORT      0x22A
#define SB16_WRITE_PORT     0x22C
#define SB16_POLL_PORT      0x22E
#define SB16_POLL_PORT_16   0x22F

int sb16_resetDSP();
void sb16_setupIRQ();
int sb16_setup(dev_t *d);