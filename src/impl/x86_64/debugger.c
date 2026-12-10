#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "print.h"

const char *exception_names[] = {
    [0] = "Division by zero",
    [1] = "Debug",
    [2] = "Non-maskable Interrupt",
    [3] = "Break",
    [4] = "Overflow",
    [5] = "Bound Range Exceeded",
    [6] = /*"Instruction pas claire"*/ "Illegal/Unknown Instruction",
    [7] = "Device Not Available",
    [8] = "Double Fault",
    [9] = "Coprocessor Segment Overrun",
    [10] = "Invalid TSS",
    [11] = "Segment Not Present",
    [12] = "Stack-Segment Fault",
    [13] = "General Protection Fault",
    [14] = "Fault Paged",
    [15] = "Reserved",
    [16] = "x87 Floating-Point Exception",
    [17] = "Alignment Check",
    [18] = "Machine Check",
    [19] = "SIMD Floating-Point Exception",
    [20] = "Virtualization Exception",
    [21] = "Control Protection Exception",
    [22] = "Reserved",
    [23] = "Reserved",
    [24] = "Reserved",
    [25] = "Reserved",
    [26] = "Reserved",
    [27] = "Reserved",
    [28] = "Hypervisor Injection Exception",
    [29] = "VMM Communication Exception",
    [30] = "Security Exception",
    [31] = "Reserved"
};

#define DEBUG_MAGNETUDE 8

void debugger(int n) {
    print_set_color(PRINT_COLOR_BLACK, PRINT_COLOR_LIGHT_RED);
    print_str(exception_names[n]);
    print_char(10);

    uint64_t *rbp;
    // Read base pointer
    __asm__ volatile("mov %%rbp, %0" : "=r"(rbp));

    uint64_t *frame = rbp;
    uint64_t *last;
	for (size_t i = 0; i < DEBUG_MAGNETUDE; i++) {
		if (!frame || frame[0] == 0) break;

		uint64_t ret_addr = frame[1];
		print_uint64_hex(ret_addr);
        print_str(" (");
        print_uint64_hex((uint64_t)&frame[1]);
		print_str(")\n");

        if (i==2) last = (uint64_t *)frame[1];

		frame = (uint64_t *)frame[0]; // walk up the chain
	}

    for (int i = -64; i < 64; i++) {
        if (i%16 == 0) {
            print_char(10);
            print_uint64_hex((uint64_t)((uint8_t *)last + i));
            print_str(" : ");
        }
		print_uint64_hex(((uint8_t *)last)[i]);
        print_char(' ');
	}

    for (;;) {;;} // halt the OS
}

void display_stack() {
    uint64_t *rbp;
    // Read base pointer
    __asm__ volatile("mov %%rbp, %0" : "=r"(rbp));

    int col = print_get_col(), row = print_get_row(), r2;
    print_move_char(50, 0);

    print_str("live stack reaction :\n");

    uint64_t *frame = rbp;

    
	for (size_t i = 0; i < DEBUG_MAGNETUDE; i++) {
		if (!frame || frame[0] == 0) break;

		uint64_t ret_addr = frame[1];
        r2 = print_get_row();
        print_move_char(50, r2);
		print_uint64_hex(ret_addr);
		print_str("\n");

		frame = (uint64_t *)frame[0]; // walk up the chain
	}

    print_move_char(col, row);
}

void print_stackaddr() {
    uint64_t *rbp;
    __asm__ volatile("mov %%rbp, %0" : "=r"(rbp));
    print_str("stack : ");
    print_uint64_hex((uint64_t)rbp);
    print_char(10);
}

bool are_interrupts_enabled(){
    unsigned long flags;
    asm volatile ( "pushf\n\t"
                   "pop %0"
                   : "=g"(flags) );
    return flags & (1 << 9);
}