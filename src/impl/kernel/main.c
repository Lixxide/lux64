#include <stdbool.h>
#include "print.h"
#include "keyboard.h"
#include "x86_64/rtc.h"
#include "dev.h"
#include "mem.h"
#include "string.h"
#include "sb16.h"
#include "disk.h"
#include "vfs.h"
#include "fat.h"
#include "apploader.h"

void handle_input(struct KeyboardEvent event) {
    if (event.type == KEYBOARD_EVENT_TYPE_MAKE) {
        print_set_color(PRINT_COLOR_BLUE, PRINT_COLOR_WHITE);
        print_char(to_ascii(event.code));
    } else if (event.type == KEYBOARD_EVENT_TYPE_BREAK) {
    }
}

char cmdbuf[300] = {0};
char *cmdptr = cmdbuf;

//test
void test() {
    //asm volatile("int $1");
    print_str("on peut lancer des applis :3\n");
    asm volatile("int $1");
}
//c'est un test

extern char charbuf[];
extern char *charbufptr;
extern bool are_interrupts_enabled();
extern void init_callFiles();

// TODO : mouse and terminal
void kernel_loop() {
    char c;
    int tick = 0;
    print_set_color(PRINT_COLOR_LIGHT_CYAN, PRINT_COLOR_BLACK);
    print_str("$ ");
    print_set_color(PRINT_COLOR_GREEN, PRINT_COLOR_BLACK);
    while (1) {
        read_keyboard(&c, 0, 0);
        if (c) {
            print_char(c);
            if (c == 10) {
                print_set_color(PRINT_COLOR_LIGHT_CYAN, PRINT_COLOR_BLACK);
                if (!strncmp(cmdbuf, "EXEC ", 5)) {
                    loadApp(cmdbuf + 5);
                    //for (int i=0; i<64; i++) print_uint64_hex(charbuf[i]);
                    //print_uint64_hex((uint64_t)charbuf);
                    //print_uint64_dec((uint64_t)charbufptr - (uint64_t)charbuf);
                    if (!are_interrupts_enabled()) {
                        asm volatile("sti");
                    }
                } else if (!strncmp(cmdbuf, "CAT", 3)) {
                    print_str("/\\__/\\\n");
                    print_str("  -  -\n");
                    print_str("   W\n");
                } else {
                    print_str(cmdbuf);
                    print_str(" not a valid command\n");
                }
                for (int i = 0; i < 300; i++) cmdbuf[i] = 0;
                cmdptr = cmdbuf;
                print_str("$ ");
                print_set_color(PRINT_COLOR_GREEN, PRINT_COLOR_BLACK);
            } else {
                *cmdptr = c;
                cmdptr++;
            }
        }
    }
}

extern void print_reg();
extern void print_stackaddr();
extern void handle_syscall(long long a0, long long a1, long long a2, long long a3, long long a4);

// TODO : decent interface for video devices
extern void vga_draw_cool_pattern();
extern void vga_write_palette256();
extern void set_vga_mode_0x13();
extern void vga_draw_image(int sx, int sy, int w, int h, uint8_t *buf);

void kernel_main() {
    print_clear();
    print_set_color(PRINT_COLOR_YELLOW, PRINT_COLOR_BLACK);
    print_str("Welcome to LUx64 OS (Lixxide's Useless x64 OS) (build X02)\n");
    
    keyboard_init();
    keyboard_set_handler(handle_input);

    detect_devices();
    list_dev(); 
    mnt_init();
    init_callFiles();

    //test --------------------------------------
    //je fais de mon mieux
    fat_BS_t bs;
    int fs = FAT_readBS(devlist[2], &bs);
    int found;
    
    fat_dir_entry_t testentry = FAT_findPath(devlist[2], &bs, fs, "test.txt", &found);

    testentry.first_low

    FAT_writeClustersWithFirst(devlist[2], &bs, fs, 2, int *buf, int len)
    //---------------------------------------------

    /*set_vga_mode_0x13();
    vga_write_palette256();
    //vga_draw_image(0, 0, 160, 200, luxbg_map);
    vga_draw_cool_pattern();*/

    //print_set_color(PRINT_COLOR_GREEN, PRINT_COLOR_BLACK);

    //kernel_loop();
    for (;;) {}
}

