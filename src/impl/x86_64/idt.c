#include <stddef.h>
#include <stdint.h>
#include "x86_64/gdt.h"
#include "x86_64/idt.h"
#include "x86_64/pic.h"

#define IDT_IRQ0_TIMER 0x20
#define IDT_IRQ1_KEYBOARD 0x21

#define IDT_GATE_PRESENT (1 << 7)
#define IDT_GATE_DPL0 (0b00 << 5)
#define IDT_GATE_DPL1 (0b01 << 5)
#define IDT_GATE_DPL2 (0b10 << 5)
#define IDT_GATE_DPL3 (0b11 << 5)
#define IDT_GATE_TYPE_INTERRUPT 0xE

#define IDT_ENTRY_TYPE_INTERRUPT (IDT_GATE_PRESENT | IDT_GATE_DPL0 | IDT_GATE_TYPE_INTERRUPT)

struct IdtEntry {
	uint16_t offset_low;
	uint16_t selector;
	uint8_t  ist;
	uint8_t  type;
	uint16_t offset_mid;
	uint32_t offset_high;
	uint32_t reserved;
} __attribute__((packed));

struct IdtPtr {
	uint16_t limit;
	uint64_t base;
} __attribute__((packed));

struct IdtEntry idt[256] __attribute__((aligned(16)));
struct IdtPtr idt_ptr;

void (*idt_handler_keyboard_user)();

extern void idt_load(struct IdtPtr* idt_ptr);

void idt_set_entry(uint8_t vector, uint64_t isr_addr, uint16_t selector, uint8_t type) {
	idt[vector] = (struct IdtEntry) {
		.offset_low = (uint16_t) (isr_addr >> 0),
		.selector = selector,
		.ist = 0,
		.type = type,
		.offset_mid = (uint16_t) (isr_addr >> 16),
		.offset_high = (uint32_t) (isr_addr >> 32),
		.reserved = 0,
	};
}

extern void idt_handler_keyboard_wrapped();

void idt_handler_keyboard() {
	if (idt_handler_keyboard_user != NULL) {
		idt_handler_keyboard_user();
	}
	
	pic_eoi_master();
}

extern void debugger(int n);

void dbg0() {debugger(0);}
void dbg1() {debugger(1);}
void dbg2() {debugger(2);}
void dbg3() {debugger(3);}
void dbg4() {debugger(4);}
void dbg5() {debugger(5);}
void dbg6() {debugger(6);}
void dbg7() {debugger(7);}
void dbg8() {debugger(8);}
void dbg9() {debugger(9);}
void dbg10() {debugger(10);}
void dbg11() {debugger(11);}
void dbg12() {debugger(12);}
void dbg13() {debugger(13);}
void dbg14() {debugger(14);}
void dbg15() {debugger(15);}
void dbg16() {debugger(16);}
void dbg17() {debugger(17);}
void dbg18() {debugger(18);}
void dbg19() {debugger(19);}
void dbg20() {debugger(20);}
void dbg21() {debugger(21);}
void dbg22() {debugger(22);}
void dbg23() {debugger(23);}
void dbg24() {debugger(24);}
void dbg25() {debugger(25);}
void dbg26() {debugger(26);}
void dbg27() {debugger(27);}
void dbg28() {debugger(28);}
void dbg29() {debugger(29);}
void dbg30() {debugger(30);}
void dbg31() {debugger(31);}

extern void syscall_hndl();

extern void print_str(char *str);
void temporary_call() {
	print_str("OK");
}

void idt_init() {
	pic_remap();
	
	idt_ptr.limit = (sizeof(struct IdtEntry) * 256) - 1;
	idt_ptr.base = (uint64_t) &idt;
	
	idt_set_entry(IDT_IRQ1_KEYBOARD, (uint64_t) idt_handler_keyboard_wrapped, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);

	idt_set_entry(0, (uint64_t)dbg0, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(1, (uint64_t)dbg1, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(2, (uint64_t)dbg2, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(3, (uint64_t)dbg3, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(4, (uint64_t)dbg4, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(5, (uint64_t)dbg5, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(6, (uint64_t)dbg6, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(7, (uint64_t)dbg7, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(8, (uint64_t)dbg8, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(9, (uint64_t)dbg9, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(10, (uint64_t)dbg10, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(11, (uint64_t)dbg11, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(12, (uint64_t)dbg12, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(13, (uint64_t)dbg13, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(14, (uint64_t)dbg14, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(15, (uint64_t)dbg15, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(16, (uint64_t)dbg16, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(17, (uint64_t)dbg17, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(18, (uint64_t)dbg18, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(19, (uint64_t)dbg19, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(20, (uint64_t)dbg20, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(21, (uint64_t)dbg21, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(22, (uint64_t)dbg22, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(23, (uint64_t)dbg23, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(24, (uint64_t)dbg24, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(25, (uint64_t)dbg25, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(26, (uint64_t)dbg26, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(27, (uint64_t)dbg27, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(28, (uint64_t)dbg28, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(29, (uint64_t)dbg29, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(30, (uint64_t)dbg30, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(31, (uint64_t)dbg31, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	idt_set_entry(0x80, (uint64_t)syscall_hndl, GDT_SELECTOR_CS_KERNEL, IDT_ENTRY_TYPE_INTERRUPT);
	
	idt_load(&idt_ptr);
	
	asm volatile("sti");
}

void idt_set_handler_keyboard(void (*handler)()) {
	idt_handler_keyboard_user = handler;
}
