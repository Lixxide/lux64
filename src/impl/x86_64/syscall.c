#include "print.h"
#include "vfs.h"

typedef enum {
    RAX,
    RDI,
    RSI,
    RCX,
    R8,
    R9
} regs_t;

void arg_reg(int a1, int a2, int a3, int a4, int a5, int a6) {
    uint64_t regs[4];

    __asm__("" : "=a"(regs[0]));
    __asm__("" : "=D"(regs[1]));
    __asm__("" : "=S"(regs[2]));
    __asm__("" : "=c"(regs[3]));

    register long long r8 __asm__ ("r8");
    __asm__ ("" :"=r"(r8)); 

    register long long r9 __asm__ ("r9");
    __asm__ ("" :"=r"(r9)); 

    print_str("Classic regs : \n");
    for(int i = 0; i < 4; i++){ print_uint64_dec(regs[i]); print_char(10);}
    print_str("R8 : ");
    print_uint64_dec(r8);
    print_char(10);
    print_str("R9 : ");
    print_uint64_dec(r9);
    print_char(10);
}

void print_reg() {
    uint64_t regs[4];

    __asm__("" : "=a"(regs[0]));
    __asm__("" : "=D"(regs[1]));
    __asm__("" : "=S"(regs[2]));
    __asm__("" : "=c"(regs[3]));

    register long long r8 __asm__ ("r8");
    __asm__ ("" :"=r"(r8)); 

    register long long r9 __asm__ ("r9");
    __asm__ ("" :"=r"(r9)); 

    print_str("Classic regs : \n");
    for(int i = 0; i < 4; i++){ print_uint64_dec(regs[i]); print_char(10);}
    print_str("R8 : ");
    print_uint64_dec(r8);
    print_char(10);
    print_str("R9 : ");
    print_uint64_dec(r9);
    print_char(10);
}

FILE_t files[50];

void init_callFiles() {
    files[0] = open("/dev/key_ps2_0", "r");
    files[1] = open("/dev/vga_text_0", "w");
    files[2] = open("/dev/vga_text_0", "w");
}

void handle_syscall(long long a0, long long a1, long long a2, long long a3, long long a4) {

    uint64_t rax, res;
    __asm__("" : "=a"(rax));
    
    switch (rax) {
        case 0:
            // read
            res = read(files[a0].path, (uint8_t *)a1, a2);
            break;
        case 1:
            // write (since write is not functionnal, nothing)
            //print_str("WARNING : write is not functionnal\n");
            res = 1;
            write(files[a0].path, (uint8_t *)a1, a2);
            break;
        case 2:
            for (int i=0; i<50; i++) {
                if (!files[i].permissions) {
                    res = i;
                    files[i] = open((char *)a0, (char *)a1);
                    break;
                }
            }
            break;
        case 3:
            // close
            files[a0].permissions = 0;
            break;
        case 4:
            print_str("Test syscall\n");
            res = 849;
            break;
        
        default:
            print_str("ERROR : unsupported call\n");
            res = -1;
    }

    asm volatile("mov %0, %%rax" :: "r"(res) :"rax");
    /* __asm__("" : "=a"(rax));
    print_str("RAX = ");
    print_uint64_dec(rax); */
}

void testSyscalls() {
    uint64_t call = 4, out;
    asm volatile("mov %0, %%rax \n\t" "int $128\n\t" "mov %%rax, %0" :"=r"(out): "r"(call) :"rax");
    print_uint64_dec(out);
}