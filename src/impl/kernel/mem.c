#include "mem.h"

uint8_t progBuffer[progBufferSize]; // 64Mb

uint8_t *memptr;

void * memcpy( uint8_t * destination, const uint8_t * source, size_t size ) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

void * memset(uint8_t * destination, int val, size_t size ) {
    for (int i = 0; i < size; i++) {
        destination[i] = val;
    }
}

int strncmp( const char * first, const char * second, int size) {
    int a;
    for (int i = 0; i < size; i++) {
        a = first[i] - second[i];
        if (a != 0) return a;
        if (!first[i] || !second[i]) return 0;
    }
    return 0;
}