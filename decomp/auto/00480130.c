#include "../decomp.h"

/* calls vtable hooks on this->[0x50] and this, clears slot arg in table [0x28], returns field at +4 of 8-byte entry arg in table [0x60] */
GAME_FN(0x480130, THISCALL, uint32_t, sub_480130_480130, (uint32_t self, uint32_t arg)) {
    uint32_t a = arg;
    uint32_t obj = FIELD(uint32_t, self, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, (uint32_t)(uintptr_t)&a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 8), self, a, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, self, 0x28), a * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, self, 0x60), a * 8 + 4);
}
