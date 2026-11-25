#include <stdint.h>
#include <stddef.h>

// later check this :
// https://www.gnu.org/software/grub/manual/multiboot2/html_node/Boot-information-format.html#Boot-information-format
#define progBufferSize 64 * 1024 * 1024
extern uint8_t progBuffer[progBufferSize];

void *malloc(int size);
void * memcpy( uint8_t * destination, const uint8_t * source, size_t size );
void * memset(uint8_t * destination, int val, size_t size );
int strncmp( const char * first, const char * second, int size);

#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))