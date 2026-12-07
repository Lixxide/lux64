#include <stdint.h>
#include <stddef.h>
#include "dev.h"

typedef enum {
    FS_NONE, // no mount
    FS_RAW, // raw data
    FS_FAT // FAT Filesystem
} filesystem_t;

typedef struct {
    filesystem_t fs;
    dev_t dev;
    char point[256];
} mntPoint_t;

void mount(dev_t dev, char *point, filesystem_t fs);
void mnt_init();

void write(char *path, uint8_t *buf, int bufsz);
int read(char *path, uint8_t *buf, int bufsz);



#define MAIN_DISK devlist[2]

#define FILE_PERM_R 1
#define FILE_PERM_W 2
#define FILE_PERM_A 4

/*
 ``r''   Open text file for reading.  The stream is positioned at the
         beginning of the file.

 ``r+''  Open for reading and writing.  The stream is positioned at the
         beginning of the file.

 ``w''   Truncate file to zero length or create text file for writing.
         The stream is positioned at the beginning of the file.

 ``w+''  Open for reading and writing.  The file is created if it does not
         exist, otherwise it is truncated.  The stream is positioned at
         the beginning of the file.

 ``a''   Open for writing.  The file is created if it does not exist.  The
         stream is positioned at the end of the file.  Subsequent writes
         to the file will always end up at the then current end of file,
         irrespective of any intervening fseek(3) or similar.

 ``a+''  Open for reading and writing.  The file is created if it does not
         exist.  The stream is positioned at the end of the file.  Subse-
         quent writes to the file will always end up at the then current
         end of file, irrespective of any intervening fseek(3) or similar.
*/

typedef struct {
    char path[256];
    uint8_t permissions;
} FILE_t;

FILE_t open(char *path, char *mode);

