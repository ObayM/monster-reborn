#include "../decomp.h"

/* forwards an argument to two virtual methods, reloading the vtable between calls */
GAME_FN(0x44c6e0, THISCALL, uint32_t, Screen_CallBothHooks, (uint32_t self, uint32_t arg)) {
    uint32_t vtable = *(uint32_t *)self;
    CALL_THIS(*(uint32_t *)(vtable + 0x4), self, arg);
    vtable = *(uint32_t *)self;
    return CALL_THIS(*(uint32_t *)(vtable + 0x8), self, arg);
}
