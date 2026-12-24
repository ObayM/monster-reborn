#include "../decomp.h"

/* forwards a virtual call to vtable slot 0x10 with (arg + 0x120) */
GAME_FN(0x549060, THISCALL, uint32_t, Object_CallSlot10_549060, (void *self, uint32_t value)) {
    void **vtbl = *(void ***)self;
    return CALL_THIS((uint32_t)vtbl[4], self, value + 0x120);
}
