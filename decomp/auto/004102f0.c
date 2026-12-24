#include "../decomp.h"

/* resets the object's vtable pointer and calls the base cleanup routine */
GAME_FN(0x4102f0, THISCALL, uint32_t, sub_4102f0, (void *self)) {
    *(uint32_t *)self = 0x5da58c;
    return CALL_CDECL(0x494000, (uint32_t)self);
}
