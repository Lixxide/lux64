#include <stdint.h>
#include <stddef.h>
#include "dev.h"
#include "mem.h"
#include "print.h"
#include "string.h"
#include "fat.h"

#include "vfs.h"

mntPoint_t mountPoints[256];

void mount(dev_t dev, char *point, filesystem_t fs) {
    for (int i = 0; i<256; i++) {
        if (mountPoints[i].fs == FS_NONE) {
            mountPoints[i].fs = fs;
            mountPoints[i].dev = dev;
            memcpy((uint8_t *)mountPoints[i].point, point, strlen(point) + 1);
        }
    }
}

void mnt_init() {
    for (int i = 0; i<MAX_DEVICES; i++) {
        if (devlist[i].name[0]) {
            memcpy((uint8_t *)mountPoints[i].point, "/dev/", 5);
            memcpy((uint8_t *)mountPoints[i].point + 5 , (uint8_t *)devlist[i].name, 12);
            mountPoints[i].dev = devlist[i];
            //print_str(mountPoints[i].point);
            mountPoints[i].fs = FS_RAW;
        } else {
            mountPoints[i].fs = FS_NONE;
        }
    }
}

char *findPoint(char *path, int *result) {
    for (int i = 0; i<MAX_DEVICES; i++) {
        if (mountPoints[i].fs != FS_NONE) {
            int sz = strlen(mountPoints[i].point);
            if (strncmp(mountPoints[i].point, path, sz) == 0) {
                //print_str(mountPoints[i].point);
                *result = i;
                return path + sz;
            }
        }
    }
    *result = -1;
    return path;
}

void write(char *path, uint8_t *buf, int bufsz) {
    // flm

    // find point
    int id;
    char *localpath = findPoint(path, &id) + 1; // skip '/'
    //print_uint64_dec(id);

    if (id != -1) {
        // if point is char idk
        if (mountPoints[id].dev.type == DEV_TYPE_BLOCK) {
            if (mountPoints[id].fs == FS_RAW) {
                print_str("nope :3\n");
            } else if (mountPoints[id].fs == FS_FAT) {
                FAT_writeFile(mountPoints[id].dev, localpath, buf, bufsz); 
            }
        } else if (mountPoints[id].dev.type == DEV_TYPE_CHAR) {
            //print_str(mountPoints[id].dev.name);
            //print_uint64_hex((uint64_t)buf);
            for (int i = 0; i < bufsz ; i++) {
                WRITE_CHAR(mountPoints[id].dev, &buf[i]);
                //print_uint64_hex(buf[i]);
            }
        }
    } else {
        //FAT_writeFile(MAIN_DISK, path + 1, buf, bufsz); 
        print_str("not working\n");
    }
    


    // if block, do shit depending on fs, else main disk
    
}

int read(char *path, uint8_t *buf, int bufsz) {
    // flm
    
    int id;
    char *localpath = findPoint(path, &id) + 1; // skip '/'

    if (id != -1) {
        // if point is char idk
        if (mountPoints[id].dev.type == DEV_TYPE_BLOCK) {
            if (mountPoints[id].fs == FS_RAW) {
                print_str("nope :3\n");
                return -1;
            } else if (mountPoints[id].fs == FS_FAT) {
                print_str(localpath);
                print_str(mountPoints[id].dev.name);
                return FAT_readFile(mountPoints[id].dev, localpath, buf, bufsz); 
            }
        } else if (mountPoints[id].dev.type == DEV_TYPE_CHAR) {
            for (int i = 0; i < bufsz ; i++) {
                READ_CHAR(mountPoints[id].dev, &buf[i]);
                // on peut pas attendre donc rip
            }
        }
    } else {
        return FAT_readFile(MAIN_DISK, path + 1, buf, bufsz); 
    }
}


FILE_t open(char *path, char *mode) {
    FILE_t f;
    memcpy(f.path, path, strlen(path));

    f.permissions = 0;
    while (*mode) {
        if (*mode == 'r' || *mode == 'R') f.permissions |= FILE_PERM_R;
        if (*mode == 'w' || *mode == 'W') f.permissions |= FILE_PERM_W;
        if (*mode == 'a' || *mode == 'A') f.permissions |= FILE_PERM_A;
        if (*mode == '+') f.permissions |= FILE_PERM_W | FILE_PERM_W;
        mode++;
    }

    return f;
}

