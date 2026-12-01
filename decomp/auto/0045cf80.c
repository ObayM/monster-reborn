#include "../decomp.h"

/* constructor: sets vtable 0x5db620, flag=1, stores arg, clears next, then registers itself with 0x5f3318 */
GAME_FN(0x45cf80, THISCALL, void *, sub_45cf80_45cf80, (void *self, uint32_t arg)) {
    uint32_t ebx0, ebp0, edi0, esi0;
    __asm__ volatile("" : "=b"(ebx0));
    __asm__ volatile("mov %%ebp, %0" : "=r"(ebp0));
    __asm__ volatile("mov %%fs:0x1ff0, %0\n mov -12(%0), %0" : "=r"(edi0));
    __asm__ volatile("mov %%fs:0x1ff0, %0\n mov -8(%0), %0" : "=r"(esi0));
    ORIG_STACK(uint32_t, 0x0) = esi0;
    ORIG_STACK(uint32_t, 0x10) = (uint32_t)self;
    FIELD(uint32_t, self, 0x0) = 0x5db620;
    FIELD(uint8_t, self, 0x4) = 1;
    FIELD(uint32_t, self, 0x8) = arg;
    FIELD(uint32_t, self, 0xc) = 0;
    CALL_THIS(0x45d4f0, (void *)0x5f3318, (uint32_t)&ORIG_STACK(uint32_t, 0x4), (uint32_t)&ORIG_STACK(uint32_t, 0x10));
    ORIG_STACK(uint32_t, -12) = 0x45cfb6;
    ORIG_STACK(uint32_t, -28) = ebx0;
    ORIG_STACK(uint32_t, -32) = ebp0;
    ORIG_STACK(uint32_t, -36) = (uint32_t)self;
    ORIG_STACK(uint32_t, -40) = edi0;
    return self;
}
