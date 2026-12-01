#include "../decomp.h"

static inline uint32_t entry_reg_447960(int off) {
    uint32_t v;
    __asm__ volatile("movl %%fs:0x1ff0,%0\n\tmovl (%0,%1),%0" : "=&r"(v) : "r"(off));
    return v;
}

/* like the host's guest call, but ebx/esi/edi/ebp start with the original's values instead of 0, so the
 * callees push the same register contents on the stack as when the original ran */
typedef struct { uint32_t ebx, esi, edi, ebp; } Regs_447960;
uint32_t gcall_regs_447960(uint32_t fn, uint32_t ecx, uint32_t edx, int n, const uint32_t *args, const Regs_447960 *r);
__asm__(".text\n.globl gcall_regs_447960\ngcall_regs_447960:\n"
        "push %ebp\n mov %esp, %ebp\n push %ebx\n push %esi\n push %edi\n"
        "pushl %fs:0x1ff0\n pushl %fs:0x1ff4\n"
        "mov %esp, %fs:0x1ff0\n"
        "mov 20(%ebp), %ecx\n"
        "mov %fs:0x1ff4, %edi\n"
        "lea 4(,%ecx,4), %eax\n"
        "sub %eax, %edi\n"
        "mov %edi, %ebx\n"
        "movl $0xb0fff0, (%edi)\n"
        "add $4, %edi\n"
        "mov 24(%ebp), %esi\n"
        "cld\n rep movsl\n"
        "mov 8(%ebp), %eax\n"
        "mov 12(%ebp), %ecx\n"
        "mov 16(%ebp), %edx\n"
        "mov %ebx, %esp\n"
        "mov 28(%ebp), %edi\n"
        "mov 0(%edi), %ebx\n mov 4(%edi), %esi\n mov 12(%edi), %ebp\n mov 8(%edi), %edi\n"
        "jmp *%eax\n");

/* constructor: base init, then sets sub-object vtables and default fields */
GAME_FN(0x447960, THISCALL, uint32_t, sub_447960_447960, (uint32_t self)) {
    uint32_t ebx_in, ebp_in, fs0, esi_in, edi_in, edi;
    Regs_447960 regs;
    static const uint32_t one = 1, none;
    uint8_t alloc_pad;
    __asm__ volatile("" : "=b"(ebx_in), "+c"(self));
    ebp_in = *(uint32_t *)__builtin_frame_address(0);
    edi = self + 0x10;
    __asm__ volatile("movl %%fs:0,%0" : "=r"(fs0));
    esi_in = entry_reg_447960(-8);
    edi_in = entry_reg_447960(-12);
    ORIG_STACK(uint32_t, 0x1c) = 0xffffffff;
    ORIG_STACK(uint32_t, 0x18) = 0x5d2a38;
    ORIG_STACK(uint32_t, 0x14) = fs0;
    ORIG_STACK(uint32_t, 8) = ebx_in;
    ORIG_STACK(uint32_t, 4) = esi_in;
    ORIG_STACK(uint32_t, 0) = edi_in;
    ORIG_STACK(uint32_t, 0x10) = self;
    __asm__ volatile("movl %0,%%fs:0" : : "r"((uint32_t)&ORIG_STACK(uint32_t, 0x14)) : "memory");
    regs.ebx = ebx_in; regs.esi = self; regs.edi = edi_in; regs.ebp = ebp_in;
    gcall_regs_447960(0x45cf80, self, 0, 1, &one, &regs);
    ORIG_STACK(uint32_t, -8) = 0x447988;
    ORIG_STACK(uint32_t, 0x1c) = 0;
    regs.ebx = 0; regs.esi = self; regs.edi = edi; regs.ebp = ebp_in;
    gcall_regs_447960(0x549520, edi, 0, 0, &none, &regs);
    ORIG_STACK(uint32_t, -4) = 0x447998;
    alloc_pad = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint8_t, edi, 0x5c) = alloc_pad;
    FIELD(uint32_t, edi, 0x60) = 0;
    FIELD(uint32_t, edi, 0x64) = 0;
    FIELD(uint32_t, edi, 0x68) = 0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = alloc_pad;
    FIELD(uint32_t, edi, 0x80) = 0;
    FIELD(uint32_t, edi, 0x84) = 0;
    FIELD(uint32_t, edi, 0x88) = 0;
    FIELD(uint32_t, edi, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x9c) = 0x5db008;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint8_t, self, 0xc5) = 0;
    FIELD(uint32_t, self, 0) = 0x5dafdc;
    FIELD(uint8_t, self, 0xc0) = 1;
    FIELD(uint8_t, self, 0xc1) = 0;
    FIELD(uint8_t, self, 0xbc) = 0;
    FIELD(uint8_t, self, 0xc2) = 0;
    FIELD(uint8_t, self, 0xbf) = 0;
    FIELD(uint8_t, self, 0xbd) = 0;
    FIELD(uint8_t, self, 0xc3) = 1;
    FIELD(uint8_t, self, 0xc4) = 0;
    __asm__ volatile("movl %0,%%fs:0" : : "r"(fs0) : "memory");
    return self;
}
