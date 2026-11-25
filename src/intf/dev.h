#ifndef DEV_H
#define DEV_H

// devices
// also connect device to streams ?
// wawawawawawawa

#include <stdint.h>
#include <stddef.h>

// rajouter un message pour se foutre la geule de l'utilisateur si tous les flux d'entrée de charactères not pas la perm w
#define DEV_TYPE_CHAR 0
#define DEV_TYPE_BLOCK 1

#define DEV_PERM_R 1
#define DEV_PERM_W 2

#define DEV_CAT_PS2KEYBOARD 0
#define DEV_CAT_VGATEXT     1
#define DEV_CAT_IDE         2

extern char *cat_names[];

typedef struct {
    uint8_t type; // storage or char
    uint8_t permissions; // rw
    uint8_t id;
    uint8_t category;
    int position; // if storage : sector we are at
    void (*write_func)(uint8_t *, void *, int); // buf, id, size
    void (*read_func)(uint8_t *, void *, int); // buf, id, size
    char name[12];
    void *internal;
} dev_t;

#define READ_BLOCK(dev, buf, sz, pos) if (dev.permissions & DEV_PERM_R) {dev.position = pos; dev.read_func(buf, (void *)&dev, sz); }
#define WRITE_BLOCK(dev, buf, sz, pos) if (dev.permissions & DEV_PERM_W) {dev.position = pos; dev.write_func(buf, (void *)&dev, sz);}

#define READ_CHAR(dev, pchar) if (dev.permissions & DEV_PERM_R) dev.read_func(pchar, (void *)&dev, 1)
#define WRITE_CHAR(dev, pchar) if (dev.permissions & DEV_PERM_W) dev.write_func(pchar, (void *)&dev, 1)

#define MAX_DEVICES 256
#define MAX_STREAMS 256

extern dev_t devlist[MAX_DEVICES];
extern dev_t streams[MAX_STREAMS];

void list_dev();
void detect_devices();

#endif