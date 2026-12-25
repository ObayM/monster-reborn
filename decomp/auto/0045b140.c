#include "../decomp.h"

/* tail-forwards to the inner object's virtual method at vtable offset 0x8c (no stack arguments) */
GAME_FN(0x45b140, THISCALL, uint32_t, Holder_CallSlot8C, (uint8_t *self)) {
    uint8_t *obj = FIELD(uint8_t *, self, 0x8);
    uint8_t *vtbl = FIELD(uint8_t *, obj, 0);
    return CALL_THIS(FIELD(uint32_t, vtbl, 0x8c), obj);
}
