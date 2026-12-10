# LUx64

An OS based on the "write your own 64bit OS" series on Youtube

The project's end goal being used on a single potato pc

# Current version 1.0.0

**Features :**

- VGA text mode

- PS/2 Keyboard (and an attempt at streams)

- IDE driver

- FAT32 driver (read)

- Basic VFS

- Very basic syscalls

- Small CLI (only `cat` and `exec [program]` commands)

**Issues :**

- keyboard skips presses

- the FAT driver can't modify nor write an entry

- Writing to a file only works if the data is the same size than the file entry's size

- Writing to a file only works if the content is less than one cluster

- The program crashes when returning to the OS


# Writing an app, and architecture :

The OS makes no use of paging (yet), and has a static 64Kb buffer to store the program

**Program Requirements :**

- No libs

- Raw binary

- `main` at the start of the binary

- Position independent code

**System Calls :**

int 0x80, with args passed by registers


# TODO :

- fix apps -> Lixxide

- make streams work -> Lixxide

- fix the syscalls themselves -> ?

- fix FAT write -> Enatsu

- format FAT -> ?
