# LUx64

An OS based on the "write your own 64bit OS" series on Youtube

The project's end goal being used on a single potato pc

# Current version 1.0.2

**Features :**

- VGA text mode

- PS/2 Keyboard (and an attempt at streams)

- IDE driver

- FAT32 driver (read)

- Basic VFS

- Very basic syscalls

- Small CLI (only `cat` and `exec [program]` commands)

- streams

**Issues :**

- keyboard skips presses

- the FAT driver can't modify nor write an entry

- Writing to a file doesn't work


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

- fix apps -> Lixxide OK

- make streams work -> Lixxide OK

- fix FAT write -> Enatsu

- format FAT -> ?
