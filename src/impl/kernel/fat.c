#include "dev.h"
#include "print.h"
#include "mem.h"
#include "string.h"
#include "fat.h"
 
int FAT_readBS(dev_t dev, fat_BS_t *bs) {

    uint8_t buf[512];
    READ_BLOCK(dev, buf, 512, 0);

    memcpy((uint8_t *)bs, buf, sizeof(fat_BS_t));

    /* if (!bs->bytes_per_sector) {
        print_str("Error : ExFAT not suported\n");
        return FAT_INVALID_SIGNATURE;
    } */

    // test fat16/12
    
    int try16 = buf[0x026];
    if (try16 == 0x28 || try16 == 0x29) {
        return FAT_12or16; // who cares ?
    } else {
        // either not fat, or fat32
        int try32 = buf[0x042];
        if (try32 == 0x28 || try32 == 0x29) {
            return FAT_32;
        } else {
            return FAT_INVALID_SIGNATURE;
        }
    }


}

// le num de cluster du dossier à la racine du disque 
int FAT_rootdirCluster(fat_BS_t *bs, int fs) {
    if (fs == FAT_12or16) {
        int fat_size = bs->table_size_16;
        if (!fat_size) print_str("Error FATSZ: fat size is 0");
        return bs->reserved_sector_count + (bs->table_count * fat_size);
    } else {
        fat_extBS_32_t *e = (fat_extBS_32_t *)(&bs->extended_section);
        unsigned int root = e->root_cluster;
        return root;
    }
}


// premier secteur du cluster, normalement un secteur c'est 512o, si ça l'est pas rip
int FAT_clusterFirstSec(fat_BS_t *bs, int cl) {
    int fat_size = bs->table_size_16;
    if (!fat_size) fat_size = ((fat_extBS_32_t *)(&bs->extended_section))->table_size_32;
    int first_data_sector = bs->reserved_sector_count + (bs->table_count * fat_size);
    return ((cl - 2) * bs->sectors_per_cluster) + first_data_sector;
}

void FAT_readCluster(dev_t dev, fat_BS_t *bs, int num, uint8_t *buf) {
    // j'espère que le buffer fait la bonne taille
    int first = FAT_clusterFirstSec(bs, num);
    READ_BLOCK(dev, buf, bs->sectors_per_cluster * bs->bytes_per_sector, first);
}

void FAT_writeCluster(dev_t dev, fat_BS_t *bs, int num, uint8_t *buf) {
    int first = FAT_clusterFirstSec(bs, num);
    WRITE_BLOCK(dev, buf, (bs->sectors_per_cluster * bs->bytes_per_sector), first);
}

int FAT_getNextClus(dev_t dev, fat_BS_t *bs, int fs, int cl) {
    // first fat sector is equal to the number of reserved sectors
    int sector = bs->reserved_sector_count;
    if (fs == FAT_12or16) {
        sector +=  (2*cl)/bs->bytes_per_sector;
    } if (fs == FAT_32) {
        sector +=  (4*cl)/bs->bytes_per_sector;
    }

    uint8_t buf[4096];

    READ_BLOCK(dev, buf, bs->bytes_per_sector, sector);

    int i;

    if (fs == FAT_12or16) {
        i = cl % (bs->bytes_per_sector * 2);
        uint16_t *b = (uint16_t *)buf;
        return b[i];
    } if (fs == FAT_32) {
        sector +=  (4*cl)/bs->bytes_per_sector;
        uint32_t *b = (uint32_t *)buf;
        return b[i];
    }
    
}

void FAT_setNextClus(dev_t dev, fat_BS_t *bs, int fs, int cl, int next) {
    // first fat sector is equal to the number of reserved sectors
    int sector = bs->reserved_sector_count;
    if (fs == FAT_12or16) {
        sector +=  (2*cl)/bs->bytes_per_sector;
    } if (fs == FAT_32) {
        sector +=  (4*cl)/bs->bytes_per_sector;
    }

    uint8_t buf[4096];

    READ_BLOCK(dev, buf, bs->bytes_per_sector, sector);

    int i;

    if (fs == FAT_12or16) {
        i = cl % (bs->bytes_per_sector * 2);
        uint16_t *b = (uint16_t *)buf;
        b[i] = next;
    } if (fs == FAT_32) {
        sector +=  (4*cl)/bs->bytes_per_sector;
        uint32_t *b = (uint32_t *)buf;
        b[i] = next;
    }
    
}

// assume that FAT12 doesn't exist
// si le le prochain cluster est l'une de ces valeurs (voir la FAT) alors c'est la fin du fichier
int terminator[] = {0, 0xFFF8, 0x0FFFFFF8};

// lis tous les clusters à partir du premier
int FAT_readClustersWithFirst(dev_t dev, fat_BS_t *bs, int fs, int fcl, uint8_t *buf) {
    int next = fcl;
    int i=0;
    while (next < terminator[fs]) {
        i++;
        FAT_readCluster(dev, bs, next, buf);
        buf += bs->sectors_per_cluster * bs->bytes_per_sector;

        // get next cluster
        next = FAT_getNextClus(dev, bs, fs, next);

    }
    return i * bs->sectors_per_cluster * bs->bytes_per_sector;
}

// lis toutes les entrées de la racine
void FAT_readRoot(dev_t dev, fat_BS_t *bs, int fs) {
    int clus = FAT_rootdirCluster(bs, fs);

    uint8_t tmp[0x10000]; // on a pas de malloc donc euhhhh
    // les trucs comme ça on les referas avec des listes

    FAT_readClustersWithFirst(dev, bs, fs, clus, tmp);

    /* for(int i=0; i<16; i++) {
        for(int j=0; j<64; j++) {
            print_char(tmp[16*i + j]);
        }
        print_str("\n");
    }

    print_str("\n--------------\n");
    print_uint64_dec(sizeof(fat_dir_entry_t));
    print_str("\n");
 */
    // Long file names are a skill issue :3

    fat_dir_entry_t *dir = (fat_dir_entry_t *)tmp;

    int i = 0;
    while (1) {
        fat_dir_entry_t entry = dir[i];
        if (!entry.name[0]) {
            break;
        }
        if (entry.first_low) {
            //print_str(entry.name);
            //print_char(10);
        }
        i++;
    }
    
}

// ls à partir du numero de cluster
void FAT_lsClus(dev_t dev, fat_BS_t *bs, int fs, int clus) {
    uint8_t tmp[0x10000];

    FAT_readClustersWithFirst(dev, bs, fs, clus, tmp);
    // Long file names are a skill issue :3

    fat_dir_entry_t *dir = (fat_dir_entry_t *)tmp;

    int i = 0;
    while (1) {
        fat_dir_entry_t entry = dir[i];
        if (!entry.name[0]) {
            break;
        }
        if (entry.first_low) {
            print_str(entry.name);
            print_char(10);
        }
        i++;
    }
    
}

// passer d'un nom de fichier au format 8.3 (ex : poulet.txt -> POULET  TXT)
// le code est affreux
void FAT_filenameConvert(char *src, char *fat_fmt) {

    for(int j = 0; j<11; j++) fat_fmt[j] = 0x20;

    int i = 0;
    while (*src != '.' && i<8 && *src != 0) {
        if (*src >= 'a' && *src <= 'z') fat_fmt[i] = *src - 0x20;
        else fat_fmt[i] = *src;

        i++;
        src++;
    }

    if (*src == 0) {
        for(int j = i; j<11; j++) fat_fmt[j] = 0x20;
    }
    if (*src == '.') src++;

    i = 8;

    while (i<11 && *src != 0) {
        if (*src >= 'a' && *src <= 'z') fat_fmt[i] = *src - 0x20;
        else fat_fmt[i] = *src;

        i++;
        src++;
    }

    while (i<11) {
        fat_fmt[i] = 0x20;
        i++;
    }

    return;
}

// fat is in the 8.3 format, txt is a regular file name
int FAT_cmpnm(char *fat, char *txt) {

    char fat2[11];
    FAT_filenameConvert(txt, fat2);

    return strncmp(fat, fat2, 11);
}

// trouve 
fat_dir_entry_t FAT_findInDir(dev_t dev, fat_BS_t *bs, int fs, int dirClus, char name[], int *found) {
    uint8_t tmp[0x10000];

    FAT_readClustersWithFirst(dev, bs, fs, dirClus, tmp);

    /* for(int i=0; i<16; i++) {
        for(int j=0; j<64; j++) {
            print_char(tmp[16*i + j]);
        }
        print_str("\n");
    }

    print_str("\n--------------\n");
    print_uint64_dec(sizeof(fat_dir_entry_t));
    print_str("\n");
 */
    // Long file names are a skill issue :3

    fat_dir_entry_t *dir = (fat_dir_entry_t *)tmp;

    char FATname[12] = {0};
    FAT_filenameConvert(name, FATname);


    int i = 0;

    fat_dir_entry_t entry;
    while (1) {
        entry = dir[i];
        if (!entry.name[0]) {
            break;
        }
        if (entry.first_low) {
            //print_str(entry.name);
            if (strncmp(FATname, entry.name, 11) == 0) {
                /* print_str(" == ");
                print_str(FATname);
                print_str("\n"); */
                *found = 1;
                return entry;
            }
            /* print_str(" != ");
            print_str(FATname);
            print_str("\n");  */
        }
        i++;
    }

    *found = 0;
    ///print_str("pas trouve :(\n");
    return entry;
}

// entree à partir du chemin
fat_dir_entry_t FAT_findPath(dev_t dev, fat_BS_t *bs, int fs, char *path, int *found) {
    int dirClus = FAT_rootdirCluster(bs, fs);
    
    uint8_t tmp[0x10000];
    FAT_readClustersWithFirst(dev, bs, fs, dirClus, tmp);
    fat_dir_entry_t *dir = (fat_dir_entry_t *)tmp;

    int f;
    fat_dir_entry_t d;

    char aaaaa[256];
    char *str = &aaaaa[0];
    memcpy(str, path, strlen(path) + 1);
    char *next = strtok(str, '/');

    while (str) {
        //print_str(str);
        d = FAT_findInDir(dev, bs, fs, dirClus, str, &f);
        dirClus = d.first_low + (d.first_hi << 16);

        if (!f) {
            *found = 0;
            return d;
        }

        FAT_readClustersWithFirst(dev, bs, fs, dirClus, tmp);
        dir = (fat_dir_entry_t *)tmp;
        
        str = next;
        next = strtok(str, '/');
    }

    *found = 1;
    return d;
}

int FAT_readFile(dev_t dev, char *name, uint8_t *buf, int bufsz) {
    fat_BS_t bs;
    int fs = FAT_readBS(dev, &bs);
    if (fs == FAT_INVALID_SIGNATURE) return -1;
    int found;
    fat_dir_entry_t entry = FAT_findPath(dev, &bs, fs, name, &found);
    if (!found) {
        buf=(void *)0;
        return -1;
    }

    uint8_t tmp[0x10000];
    FAT_readClustersWithFirst(dev, &bs, fs, entry.first_low + (entry.first_hi << 16), tmp);
    int size = MIN(bufsz, entry.size);
    memcpy(buf, tmp, size);

    return size;

}

void FAT_ls(dev_t dev, char *name) {
    print_str("---- ");
    print_str(name);
    print_str(" ----\n");

    fat_BS_t bs;
    int fs = FAT_readBS(dev, &bs);
    if (fs == FAT_INVALID_SIGNATURE) return;
    int found;
    fat_dir_entry_t entry = FAT_findPath(dev, &bs, fs, name, &found);
    if (!found) {
        print_str("!!!");
        return;
    }

    FAT_lsClus(dev, &bs, fs, entry.first_low + (entry.first_hi << 16));

}

int FAT_findFreeCluster(dev_t dev, fat_BS_t *bs, int fs) {
    int fat_size = bs->table_size_16;
    if (!fat_size) fat_size = ((fat_extBS_32_t *)(&bs->extended_section))->table_size_32;
    if (fs == FAT_12or16) fat_size/2;
    if (fs == FAT_32) fat_size/4;

    for(int i = 0; i<fat_size; i++) {
        if (FAT_getNextClus(dev, bs, fs, i) == 0) return i;
    }

    return -1;
}


void FAT_writeClustersWithFirst(dev_t dev, fat_BS_t *bs, int fs, int fcl, uint8_t *buf, int len) {
    int clusSz = bs->bytes_per_sector * bs->sectors_per_cluster;
    int clus = fcl;
    int next;

    //trouver cluster libre si pas libre cluster libre pas cluster pas libre pas
    if (fcl==0){
        clus = FAT_findFreeCluster(dev, bs, fs);
    }

    //écrire tout ce qui peut remplir entièrement des clusters, dans une boucle qui fait nombre de clusters à écrire (pleinements)
    for (int i = 0; i<len/clusSz; i++){
        FAT_writeCluster(dev, bs, clus, buf);
        
        buf += clusSz;
        next = FAT_getNextClus(dev, bs, fs, clus);

        if (!(next < 2) && !(next >= (terminator[fs] & 0xFFFFFFF0))){
            clus = next;
        } else {
            next = FAT_findFreeCluster(dev, bs, fs);
            FAT_setNextClus(dev, bs, fs, clus, next);
            clus = next;
        }
    }

    //foutre ce qui reste (qui remplit pas un clus entier) dans buffer temporaire
    int leftover = len%clusSz;
    uint8_t tmp[84900]; //:3
    memcpy(tmp, buf, leftover);

    //écrire et TERMINATER >:3
    FAT_writeCluster(dev, bs, clus, tmp);
    FAT_setNextClus(dev, bs, fs, clus, terminator[fs]); 
}

// force à celui qui va essaier de coder ça
//pourquoi j'ai accepté d'aider à faire ça moi TwT 
// >:3
void FAT_writeEntry(dev_t dev, fat_BS_t *bs, int fs, char *name, fat_dir_entry_t e) {
    print_str("I - trouve l'entrée parente de celle qu'on veut écrire\n");
    // char *pathSeparate(char *src) -> src est modifiée (retiré le nom du fichier : on a le nom du parent)
    // et renvoie le nom du fichier
    print_str("II - cherche l'entree, la modifie si elle existe ou la cree\n");
    // lire
    // chercher chaque entrée
    // si elle existe pas la creer
    print_str("III - reecrit le truc sur le disque\n");
    // FAT_writeClustersWithFirst
}

void FAT_writeFile(dev_t dev, char *name, uint8_t *buf, int bufsz) {

    fat_BS_t bs;
    int fs = FAT_readBS(dev, &bs);
    if (fs == FAT_INVALID_SIGNATURE) return;
    int found;

    fat_dir_entry_t entry = FAT_findPath(dev, &bs, fs, name, &found);


    if (!found) {
        // create file
        return;
    }

    int clusSz = bs.bytes_per_sector * bs.sectors_per_cluster;
    int clus = entry.first_low + (entry.first_hi << 16);

    entry.size = bufsz;
    //entry.nothing = 'A';

    
    /* rint_str("\n -- ");
    print_str(name);
    print_char(10);p */
    FAT_writeEntry(dev, &bs, fs, name, entry);
    /* print_char(10);
    print_str(name);
    print_char(10); */
    
    // écris un seul cluster
    FAT_writeCluster(dev, &bs, clus, buf);

    // le code pour écrire plus de clusters est pt
    // faire une fonction write with cluster et la mettre ici
    /* for(int i=0; i<(bufsz/clusSz + 1); i++) {
        //print_str(buf + (i*clusSz));
        print_uint64_dec(clus);
        FAT_writeCluster(dev, &bs, clus, buf + (i*clusSz));
        clus = FAT_getNextClus(dev, &bs, fs, clus);
        if (clus >= terminator[fs]) {
            int alloc = FAT_findFreeCluster(dev, &bs, fs);
            FAT_setNextClus(dev, &bs, fs, clus, alloc);
            clus = alloc;
        }
    }  */

}

void FAT_createFile(dev_t dev, char *name, uint8_t flags) {

    fat_BS_t bs;
    int fs = FAT_readBS(dev, &bs);

    char aaaaa[256];
    char *str = &aaaaa[0];
    memcpy(str, name, strlen(name));

    char *filename = pathSeparate(str);
    uint8_t tmp[0x10000];

    int pos = FAT_readFile(dev, str, tmp, 0x100000);
    if (pos == -1) return;

    // allocate cluster (temporary)
    int clus = FAT_findFreeCluster(dev, &bs, fs);
    FAT_setNextClus(dev, &bs, fs, clus, terminator[fs]);

    // too lazy to make the full entry
    fat_dir_entry_t e;

    e.type = flags;
    e.first_low = clus & 0xFFFF;
    e.first_hi = (clus & 0xFFFF0000) >> 16;
    char filenameFAT[12];
    FAT_filenameConvert(filename, filenameFAT);

    if (pos != 0) pos--; // skip the 0 terminator

    memcpy((uint8_t *)e.name, (uint8_t *)filenameFAT, 11);
    memcpy((uint8_t *)&tmp[pos], (uint8_t *)&e, sizeof(fat_dir_entry_t));
    tmp[pos+1] = 0;
    
    FAT_writeFile(dev, str, tmp, pos + sizeof(fat_dir_entry_t) + 1);

}
 