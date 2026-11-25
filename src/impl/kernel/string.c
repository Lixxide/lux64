#include <stdint.h>
#include <stddef.h>
#include "string.h"


char *strtok(char *s, const char delim) {
    while(*s != 0) {
        if (*s == delim) {
            *s = 0;
            return s+1;
        }
        s++;
    }
    return (void *)0;
}

size_t strlen (const char *str) {
    const char *p;

    if (!str)
        return 0;

    p = str;
    while (*p != '\0')  
        p++; 

    return p - str;
}

// returns filename
char *pathSeparate(char *src) {
    for (int i = strlen(src)-1; i>=0; i--) {
        //print_char('.');
        if (src[i] == '/') {
            src[i] = '\0';
            return &src[i+1];
        }
    }

    return src;
}