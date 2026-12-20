#pragma once

#include <stdint.h>
#include <stddef.h>

#define UIMODE_TEXT 

enum {
    PRINT_COLOR_BLACK = 0,
	PRINT_COLOR_BLUE = 1,
	PRINT_COLOR_GREEN = 2,
	PRINT_COLOR_CYAN = 3,
	PRINT_COLOR_RED = 4,
	PRINT_COLOR_MAGENTA = 5,
	PRINT_COLOR_BROWN = 6,
	PRINT_COLOR_LIGHT_GRAY = 7,
	PRINT_COLOR_DARK_GRAY = 8,
	PRINT_COLOR_LIGHT_BLUE = 9,
	PRINT_COLOR_LIGHT_GREEN = 10,
	PRINT_COLOR_LIGHT_CYAN = 11,
	PRINT_COLOR_LIGHT_RED = 12,
	PRINT_COLOR_PINK = 13,
	PRINT_COLOR_YELLOW = 14,
	PRINT_COLOR_WHITE = 15,
};

#ifndef UIMODE_TEXT
void print_set_color(uint8_t foreground, uint8_t background);
#endif

#ifdef UIMODE_TEXT 
void print_set_color(uint8_t col, ...);
#endif

void print_clear();
void print_char(char character);
void print_str(char* string);
void print_uint64_dec(uint64_t value);
void print_uint64_hex(uint64_t value);
void print_uint64_bin(uint64_t value);

void print_move_char(int c, int r);
int print_get_col();
int print_get_row();

void print_char_wrapper(unsigned char *character, void *d, int size);
