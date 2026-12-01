#include "../decomp.h"

static inline uint32_t entry_reg_564860(int off) {
    uint32_t v;
    __asm__ volatile("movl %%fs:0x1ff0,%0\n\tmovl (%0,%1),%0" : "=&r"(v) : "r"(off));
    return v;
}

/* constructor: base init, sub-object at 0x80 init, set vtable and clear fields */
GAME_FN(0x564860, THISCALL, uint8_t *, sub_564860, (uint8_t *self)) {
    /* the hook's callee depth stops at the push ecx, so the three pushed slots are passed as extra arguments */
    uint32_t ebx_in, fs0, esi_in;
    __asm__ volatile("" : "=b"(ebx_in));
    __asm__ volatile("movl %%fs:0,%0" : "=r"(fs0));
    esi_in = entry_reg_564860(-8);
    ORIG_STACK(uint32_t, 0) = fs0;
    ORIG_STACK(uint32_t, 4) = 0x5d96a8;
    ORIG_STACK(uint32_t, 8) = 0xffffffff;
    __asm__ volatile("movl %0,%%fs:0" : : "r"((uint32_t)&ORIG_STACK(uint32_t, 0)) : "memory");
    CALL_THIS(0x4a9cc0, self, esi_in, ebx_in, self);
    ORIG_STACK(uint32_t, -16) = 0x564883;
    ORIG_STACK(uint32_t, 8) = 0;
    CALL_THIS(0x544940, self + 0x80, esi_in, ebx_in, self);
    ORIG_STACK(uint32_t, -16) = 0x564894;
    FIELD(uint32_t, self, 0x00) = 0x5da90c;
    FIELD(uint32_t, self, 0xcc) = 0;
    FIELD(uint32_t, self, 0xd0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    FIELD(uint8_t, self, 0xd4) = 0;
    __asm__ volatile("movl %0,%%fs:0" : : "r"(fs0) : "memory");
    return self;
}
