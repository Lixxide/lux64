#include <stdint.h>
#include <stddef.h>

void outb(uint16_t port, uint8_t val);
uint8_t inb(uint16_t port);
void outw(uint16_t port, uint16_t val);
uint16_t inw(uint16_t port);
void insl(int port, void *addr, int cnt);
void insw(uint16_t port, uint16_t *dest, size_t c);
void outsw(uint16_t port, uint16_t *dest, size_t c);
