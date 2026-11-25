#include <stddef.h>
#include <stdint.h>
#include "print.h"

const char *exception_names[] = {
    [0] = "Division by zero",
    [1] = "Debug",
    [2] = "Non-maskable Interrupt",
    [3] = "Break",
    [4] = "Overflow",
    [5] = "Bound Range Exceeded",
    [6] = "Instruction pas claire",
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

void debugger(int n) {
    print_set_color(PRINT_COLOR_BLACK, PRINT_COLOR_LIGHT_RED);
    print_str(exception_names[n]);

    for (;;) {;;} // halt the OS
}

