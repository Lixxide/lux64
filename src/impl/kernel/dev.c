#include "print.h"
#include "keyboard.h"
#include "sb16.h"
#include "mem.h"

#include "dev.h"

dev_t devlist[MAX_DEVICES];

dev_t streams[MAX_STREAMS];

char *cat_names[] = {"key_ps2_", "vga_text_", "hd"};

extern int ide_dev_init(dev_t devs[], int start);

void detect_devices() {

    // init
    for (int i = 0; i < MAX_DEVICES; i++) {
        devlist[i].name[0] = 0;
    }

    // key
    devlist[0].type = DEV_TYPE_CHAR;
    devlist[0].permissions = DEV_PERM_R;
    devlist[0].id = 0;
    devlist[0].category = DEV_CAT_PS2KEYBOARD;
    //memcpy(devlist[0].name, "key_ps2_0", 12);
    // memcpy marche pas et j'en ai marre
    char *str = "key_ps2_0";
    for (int i = 0; i < 12; i++) {
        devlist[0].name[i] = str[i];
    }

    devlist[0].read_func = read_keyboard;
    
    // screen
    devlist[1].type = DEV_TYPE_CHAR;
    devlist[1].permissions = DEV_PERM_W;
    devlist[1].id = 0;
    devlist[1].category = DEV_CAT_PS2KEYBOARD;
    //memcpy(&devlist[1].name[0], "vga_text_0", 12);
    str = "vga_text_0";
    for (int i = 0; i < 12; i++) {
        devlist[1].name[i] = str[i];
    }
    devlist[1].write_func = print_char_wrapper;

    memcpy((uint8_t *)&streams[0], (uint8_t *)&devlist[0], sizeof(dev_t)); // stdin
    memcpy((uint8_t *)&streams[1], (uint8_t *)&devlist[1], sizeof(dev_t)); // stdout
    memcpy((uint8_t *)&streams[2], (uint8_t *)&devlist[2], sizeof(dev_t)); // stderr
    

    int index = ide_dev_init(devlist, 2);

    index += sb16_setup(&devlist[index]);

}

void list_dev() {
    print_str("Devices :\n");
    for (int i = 0; i < 5; i++) {
            print_str(devlist[i].name); 
            print_char('\n');
    }
}

dev_t *dev_from_name(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (!strncmp(devlist[i].name, name, 12)) return &devlist[i]; 
    }
    return 0;
}

void read_from_stream(uint8_t id, uint8_t *buf, int bufsz, int sector) {
    dev_t d = streams[id];
    if (d.type == DEV_TYPE_CHAR) READ_CHAR(d, buf);
    if (d.type == DEV_TYPE_BLOCK) READ_BLOCK(d, buf, bufsz, sector);
}

void write_to_stream(uint8_t id, uint8_t *buf, int bufsz, int sector) {
    dev_t d = streams[id];
    if (d.type == DEV_TYPE_CHAR) WRITE_CHAR(d, buf);
    if (d.type == DEV_TYPE_BLOCK) WRITE_BLOCK(d, buf, bufsz, sector);
}