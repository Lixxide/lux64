#include "print.h"
#include "keyboard.h"
#include "mem.h"
#include "dev.h"

#include "disk.h"

// ça devrait pas etre là mais tkt

// volé ce code au wiki osdev mdr
static inline void outb(uint16_t port, uint8_t val) { 
    __asm__ volatile ( "outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
    /* There's an outb %al, $imm8 encoding, for compile-time constant port numbers that fit in 8b. (N constraint).
     * Wider immediate constants would be truncated at assemble-time (e.g. "i" constraint).
     * The  outb  %al, %dx  encoding is the only option for all other cases.
     * %1 expands to %dx because  port  is a uint16_t.  %w1 could be used if we had the port number a wider C type */
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ volatile ( "inb %w1, %b0"
                   : "=a"(ret)
                   : "Nd"(port)
                   : "memory");
    return ret;
}

static inline void outw(uint16_t port, uint16_t val)
{
    __asm__ volatile ( "outw %w0, %w1" : : "a"(val), "Nd"(port) : "memory");
    /* There's an outb %al, $imm8 encoding, for compile-time constant port numbers that fit in 8b. (N constraint).
     * Wider immediate constants would be truncated at assemble-time (e.g. "i" constraint).
     * The  outb  %al, %dx  encoding is the only option for all other cases.
     * %1 expands to %dx because  port  is a uint16_t.  %w1 could be used if we had the port number a wider C type */
}

static inline uint16_t inw(uint16_t port)
{
    uint16_t ret;
    __asm__ volatile ( "inw %w1, %w0"
                   : "=a"(ret)
                   : "Nd"(port)
                   : "memory");
    return ret;
}

static inline void
insl(int port, void *addr, int cnt)
{
  asm volatile("cld; rep insl" :
               "=D" (addr), "=c" (cnt) :
               "d" (port), "0" (addr), "1" (cnt) :
               "memory", "cc");
}

static inline void insw(uint16_t port, uint16_t *dest, size_t c) {
    asm volatile(
        "rep insw"
        : "+D"(dest), "+c"(c)
        : "d"(port)
        : "memory"
    );
}

static inline void outsw(uint16_t port, uint16_t *dest, size_t c) {
    asm volatile(
        "rep outsw"
        : "+S"(dest), "+c"(c)
        : "d"(port)
        : "memory"
    );
}

void sleep(int ns) {
    for (int i = 0; i < 398545; i++) {
        // waste time
    }
}

unsigned char ide_buf[2048] = {0};
volatile unsigned static char ide_irq_invoked = 0;
unsigned static char atapi_packet[12] = {0xA8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

struct IDEChannelRegisters {
   unsigned short base;  // I/O Base.
   unsigned short ctrl;  // Control Base
   unsigned short bmide; // Bus Master IDE
   unsigned char  nIEN;  // nIEN (No Interrupt);
} channels[2];

struct ide_device {
   unsigned char  Reserved;    // 0 (Empty) or 1 (This Drive really exists).
   unsigned char  Channel;     // 0 (Primary Channel) or 1 (Secondary Channel).
   unsigned char  Drive;       // 0 (Master Drive) or 1 (Slave Drive).
   unsigned short Type;        // 0: ATA, 1:ATAPI.
   unsigned short Signature;   // Drive Signature
   unsigned short Capabilities;// Features.
   unsigned int   CommandSets; // Command Sets Supported.
   unsigned int   Size;        // Size in Sectors.
   unsigned char  Model[41];   // Model in string.
} ide_devices[4];

unsigned char ide_read(unsigned char channel, unsigned char reg) {
   unsigned char result;
   if (reg > 0x07 && reg < 0x0C)
      ide_write(channel, ATA_REG_CONTROL, 0x80 | channels[channel].nIEN);
   if (reg < 0x08)
      result = inb(channels[channel].base + reg - 0x00);
   else if (reg < 0x0C)
      result = inb(channels[channel].base  + reg - 0x06);
   else if (reg < 0x0E)
      result = inb(channels[channel].ctrl  + reg - 0x0A);
   else if (reg < 0x16)
      result = inb(channels[channel].bmide + reg - 0x0E);
   if (reg > 0x07 && reg < 0x0C)
      ide_write(channel, ATA_REG_CONTROL, channels[channel].nIEN);
   return result;
}

void ide_write(unsigned char channel, unsigned char reg, unsigned char data) {
   if (reg > 0x07 && reg < 0x0C)
      ide_write(channel, ATA_REG_CONTROL, 0x80 | channels[channel].nIEN);
   if (reg < 0x08)
      outb(channels[channel].base  + reg - 0x00, data);
   else if (reg < 0x0C)
      outb(channels[channel].base  + reg - 0x06, data);
   else if (reg < 0x0E)
      outb(channels[channel].ctrl  + reg - 0x0A, data);
   else if (reg < 0x16)
      outb(channels[channel].bmide + reg - 0x0E, data);
   if (reg > 0x07 && reg < 0x0C)
      ide_write(channel, ATA_REG_CONTROL, channels[channel].nIEN);
}

void ide_read_buffer(unsigned char channel, unsigned char reg, void *buffer,
                     unsigned int quads) {

    if (reg > 0x07 && reg < 0x0C)
        ide_write(channel, ATA_REG_CONTROL, 0x80 | channels[channel].nIEN);
    if (reg < 0x08)
        insl(channels[channel].base  + reg - 0x00, buffer, quads);
    else if (reg < 0x0C)
        insl(channels[channel].base  + reg - 0x06, buffer, quads);
    else if (reg < 0x0E)
        insl(channels[channel].ctrl  + reg - 0x0A, buffer, quads);
    else if (reg < 0x16)
        insl(channels[channel].bmide + reg - 0x0E, buffer, quads);
    if (reg > 0x07 && reg < 0x0C)
        ide_write(channel, ATA_REG_CONTROL, channels[channel].nIEN);
}

unsigned char ide_polling(unsigned char channel, unsigned int advanced_check) {

   // (I) Delay 400 nanosecond for BSY to be set:
   // -------------------------------------------------
   for(int i = 0; i < 4; i++)
      ide_read(channel, ATA_REG_ALTSTATUS); // Reading the Alternate Status port wastes 100ns; loop four times.

   // (II) Wait for BSY to be cleared:
   // -------------------------------------------------
   while (ide_read(channel, ATA_REG_STATUS) & ATA_SR_BSY)
      ; // Wait for BSY to be zero.

   if (advanced_check) {
      unsigned char state = ide_read(channel, ATA_REG_STATUS); // Read Status Register.

      // (III) Check For Errors:
      // -------------------------------------------------
      if (state & ATA_SR_ERR)
         return 2; // Error.

      // (IV) Check If Device fault:
      // -------------------------------------------------
      if (state & ATA_SR_DF)
         return 1; // Device Fault.

      // (V) Check DRQ:
      // -------------------------------------------------
      // BSY = 0; DF = 0; ERR = 0 so we should check for DRQ now.
      if ((state & ATA_SR_DRQ) == 0)
         return 3; // DRQ should be set

   }

   return 0; // No Error.

}

unsigned char ide_print_error(unsigned int drive, unsigned char err) {
    if (err == 0)
        return err;

    print_str("IDE:");
    if (err == 1) {print_str("- Device Fault\n     "); err = 19;}
    else if (err == 2) {
        unsigned char st = ide_read(ide_devices[drive].Channel, ATA_REG_ERROR);
        if (st & ATA_ER_AMNF)   {print_str("- No Address Mark Found    ");   err = 7;}
        if (st & ATA_ER_TK0NF)   {print_str("- No Media or Media Error    ");   err = 3;}
        if (st & ATA_ER_ABRT)   {print_str("- Command Aborted    ");      err = 20;}
        if (st & ATA_ER_MCR)   {print_str("- No Media or Media Error    ");   err = 3;}
        if (st & ATA_ER_IDNF)   {print_str("- ID mark not Found    ");      err = 21;}
        if (st & ATA_ER_MC)   {print_str("- No Media or Media Error    ");   err = 3;}
        if (st & ATA_ER_UNC)   {print_str("- Uncorrectable Data Error    ");   err = 22;}
        if (st & ATA_ER_BBK)   {print_str("- Bad Sectors    ");       err = 13;}
    } else  if (err == 3)           {print_str("- Reads Nothing    "); err = 23;}
        else  if (err == 4)  {print_str("- Write Protected    "); err = 8;}
    print_str("- [");
    print_str((const char *[]){"Primary", "Secondary"}[ide_devices[drive].Channel]); // Use the channel as an index into the array
    print_str((const char *[]){"Master", "Slave"}[ide_devices[drive].Drive]);// Same as above, using the drive
    print_str("] model : ");
    print_str(ide_devices[drive].Model);
    print_str("\n");

   return err;
}

void ide_initialize(unsigned int BAR0, unsigned int BAR1, unsigned int BAR2, unsigned int BAR3,
unsigned int BAR4) {

    int j, k, count = 0;

    // 1- Detect I/O Ports which interface IDE Controller:
    channels[ATA_PRIMARY  ].base  = (BAR0 & 0xFFFFFFFC) + 0x1F0 * (!BAR0);
    channels[ATA_PRIMARY  ].ctrl  = (BAR1 & 0xFFFFFFFC) + 0x3F6 * (!BAR1);
    channels[ATA_SECONDARY].base  = (BAR2 & 0xFFFFFFFC) + 0x170 * (!BAR2);
    channels[ATA_SECONDARY].ctrl  = (BAR3 & 0xFFFFFFFC) + 0x376 * (!BAR3);
    channels[ATA_PRIMARY  ].bmide = (BAR4 & 0xFFFFFFFC) + 0; // Bus Master IDE
    channels[ATA_SECONDARY].bmide = (BAR4 & 0xFFFFFFFC) + 8; // Bus Master IDE

    // 2- Disable IRQs:
    ide_write(ATA_PRIMARY  , ATA_REG_CONTROL, 2);
    ide_write(ATA_SECONDARY, ATA_REG_CONTROL, 2);

    // 3- Detect ATA-ATAPI Devices:
    for (int i = 0; i < 2; i++)
        for (j = 0; j < 2; j++) {

            unsigned char err = 0, type = IDE_ATA, status;
            ide_devices[count].Reserved = 0; // Assuming that no drive here.

            // (I) Select Drive:
            ide_write(i, ATA_REG_HDDEVSEL, 0xA0 | (j << 4)); // Select Drive.
            sleep(1); // Wait 1ms for drive select to work.

            // (II) Send ATA Identify Command:
            ide_write(i, ATA_REG_COMMAND, ATA_CMD_IDENTIFY);
            sleep(1); // This function should be implemented in your OS. which waits for 1 ms.
                    // it is based on System Timer Device Driver.

            // (III) Polling:
            if (ide_read(i, ATA_REG_STATUS) == 0) continue; // If Status = 0, No Device.

            while(1) {
                status = ide_read(i, ATA_REG_STATUS);
                if ((status & ATA_SR_ERR)) {err = 1; break;} // If Err, Device is not ATA.
                if (!(status & ATA_SR_BSY) && (status & ATA_SR_DRQ)) break; // Everything is right.
            }

            // (IV) Probe for ATAPI Devices:

            if (err != 0) {
                unsigned char cl = ide_read(i, ATA_REG_LBA1);
                unsigned char ch = ide_read(i, ATA_REG_LBA2);

                if (cl == 0x14 && ch == 0xEB)
                type = IDE_ATAPI;
                else if (cl == 0x69 && ch == 0x96)
                type = IDE_ATAPI;
                else
                continue; // Unknown Type (may not be a device).

                ide_write(i, ATA_REG_COMMAND, ATA_CMD_IDENTIFY_PACKET);
                sleep(1);
            }

            // (V) Read Identification Space of the Device:
            ide_read_buffer(i, ATA_REG_DATA, ide_buf, 128);

            // (VI) Read Device Parameters:
            ide_devices[count].Reserved     = 1;
            ide_devices[count].Type         = type;
            ide_devices[count].Channel      = i;
            ide_devices[count].Drive        = j;
            ide_devices[count].Signature    = *((unsigned short *)(ide_buf + ATA_IDENT_DEVICETYPE));
            ide_devices[count].Capabilities = *((unsigned short *)(ide_buf + ATA_IDENT_CAPABILITIES));
            ide_devices[count].CommandSets  = *((unsigned int *)(ide_buf + ATA_IDENT_COMMANDSETS));

            // (VII) Get Size:
            if (ide_devices[count].CommandSets & (1 << 26))
                // Device uses 48-Bit Addressing:
                ide_devices[count].Size   = *((unsigned int *)(ide_buf + ATA_IDENT_MAX_LBA_EXT));
            else
                // Device uses CHS or 28-bit Addressing:
                ide_devices[count].Size   = *((unsigned int *)(ide_buf + ATA_IDENT_MAX_LBA));

            // (VIII) String indicates model of device (like Western Digital HDD and SONY DVD-RW...):
            for(k = 0; k < 40; k += 2) {
                ide_devices[count].Model[k] = ide_buf[ATA_IDENT_MODEL + k + 1];
                ide_devices[count].Model[k + 1] = ide_buf[ATA_IDENT_MODEL + k];}
            ide_devices[count].Model[40] = 0; // Terminate String.

            count++;
        }

    // 4- Print Summary:
    for (int i = 0; i < 4; i++)
        if (ide_devices[i].Reserved == 1) {
            print_str(" Found ");
            print_str((const char *[]){"ATA", "ATAPI"}[ide_devices[i].Type]);
            print_str(" Drive "); 
            print_uint64_dec(ide_devices[i].Size / 1024 / 1024 / 2);
            print_str("Gb ");
            print_str(ide_devices[i].Model);
            print_str("\n");
        }
}

void ide_400ns_delay(uint16_t io)
{
	for(int i = 0;i < 4; i++)
		inb(io + ATA_REG_ALTSTATUS);
}

uint8_t ata_read_one(uint8_t *buf, uint32_t lba, int drivenum) {

	uint8_t drive = ide_devices[drivenum].Drive; 
	uint16_t io = ide_devices[drivenum].Channel;
    
	uint8_t cmd = 0xE0 | ((drive & 1) << 4);
    uint16_t port = (io?0x170:0x1F0);
    
    ide_write(io, ATA_REG_HDDEVSEL, (cmd | (uint8_t)((((lba >> 24)) & 0x0F))));

    while ((ide_read(io, ATA_REG_STATUS) & 0x80) != 0);  // Wait for BSY to be 0 (disk is not busy)

    ide_write(io, ATA_REG_SECCOUNT0, 1);
	ide_write(io ,ATA_REG_LBA0, (uint8_t)((lba)));
	ide_write(io, ATA_REG_LBA1, (uint8_t)((lba) >> 8));
	ide_write(io, ATA_REG_LBA2, (uint8_t)((lba) >> 16));
	ide_write(io, ATA_REG_COMMAND, ATA_CMD_READ_PIO);

	ide_print_error(drivenum, ide_polling(io, ATA_REG_ERROR ));

    while ((ide_read(io, ATA_REG_STATUS) & 0x80) != 0);  // Wait for BSY to be 0 (disk is not busy)
    while (!(ide_read(io, ATA_REG_STATUS) & 0x08));  // Wait for DRQ to be 1

    ide_400ns_delay(io);

	for(int i = 0; i < 256; i++) {
		((uint16_t *)buf)[i] = inw(port);
	}

    ide_400ns_delay(io);

}
void ata_read(uint8_t *buf, uint32_t lba, uint32_t numsects, int drivenum) {
	for(int i = 0; i < numsects; i++) {
		ata_read_one(buf, lba + i, drivenum);
		buf += 512;
	}
}

uint8_t ata_write_one(uint8_t *buf, uint32_t lba, int drivenum) {
	uint8_t drive = ide_devices[drivenum].Drive; 
	uint16_t io = ide_devices[drivenum].Channel;
    
	uint8_t cmd = 0xE0 | ((drive & 1) << 4);
    uint16_t port = (io?0x170:0x1F0);
    
    ide_write(io, ATA_REG_HDDEVSEL, (cmd | (uint8_t)((((lba >> 24)) & 0x0F))));

    while ((ide_read(io, ATA_REG_STATUS) & 0x80) != 0);  // Wait for BSY to be 0 (disk is not busy)

    ide_write(io, ATA_REG_SECCOUNT0, 1);
	ide_write(io ,ATA_REG_LBA0, (uint8_t)((lba)));
	ide_write(io, ATA_REG_LBA1, (uint8_t)((lba) >> 8));
	ide_write(io, ATA_REG_LBA2, (uint8_t)((lba) >> 16));
	ide_write(io, ATA_REG_COMMAND, ATA_CMD_WRITE_PIO);

    ide_print_error(drivenum, ide_polling(io, 1));

    while ((ide_read(io, ATA_REG_STATUS) & 0x80) != 0);  // Wait for BSY to be 0 (disk is not busy)
    while (!(ide_read(io, ATA_REG_STATUS) & 0x08));  // Wait for DRQ to be 1


    ide_400ns_delay(io);

	for(int i = 0; i < 256; i++) {
		outw(port, ((uint16_t *)buf)[i]);
	}

    ide_400ns_delay(io);
    ide_write(io, ATA_REG_COMMAND, ATA_CMD_CACHE_FLUSH);
}

void ata_write(uint8_t *buf, uint32_t lba, uint32_t numsects, int drivenum) {
	for(int i = 0; i < numsects; i++) {
		ata_write_one(buf, lba + i, drivenum);
		buf += 512;
	}
}

void dev_ide_write_wrapper(uint8_t *buf, void *device, int size) {
    dev_t *dev = (dev_t *)device;

    int n = size/512;
    if (size % 512) {
        print_str("IDE : size must be a multiple of 512, rounding down\n");
    }

    ata_write(buf, dev->position, n, dev->id);
}


void dev_ide_read_wrapper(uint8_t *buf, void *device, int size) {

    dev_t *dev = (dev_t *)device;
    
    int n = size/512;
    if (size % 512) {
        print_str("IDE : size must be a multiple of 512, rounding down\n");
    }

    ata_read(buf, dev->position, n, dev->id);
}

int ide_dev_init(dev_t devs[], int start) {
    ide_initialize(0x1F0, 0x3F6, 0x170, 0x376, 0x000);

    for (int i = 0; i < 4; i++)
        if (ide_devices[i].Reserved == 1) {
            devs[start].type = DEV_TYPE_BLOCK;
            devs[start].permissions = DEV_PERM_R | DEV_PERM_W;
            devs[start].id = i;
            devs[start].category = DEV_CAT_IDE;
            devs[start].write_func = dev_ide_write_wrapper;
            devs[start].read_func = dev_ide_read_wrapper;
            char name[4] = {'h', 'd', 'a'+i, 0};
            for (int j = 0; j < 4; j++) devs[start].name[j] = name[j];
            start++;
        }

    return start;
}

void test_drv() {
    char phrase[512] = "l'IDE fonctionne...";
    ata_write(phrase, 4, 1, 0);
    uint8_t err = ide_read(0, ATA_REG_ERROR);
    ide_print_error(0, err);
    char buf[512];
    ata_read(buf, 4, 1, 0);
    print_str(buf);
}