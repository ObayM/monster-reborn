#include "../decomp.h"

/* Returns the masked field at 0x14, or lazily evaluates it through one of two virtual calls. */
GAME_FN(0x43ad50, THISCALL, uint32_t, sub_43ad50, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0x14);
    if (v != 0) {
        return v & 0xffffff00u;
    }
    if (FIELD(uint8_t, self, 0x19) != 0) {
        uint32_t vtbl = FIELD(uint32_t, self, 0x00);
        return CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x18), self);
    }
    uint32_t obj = FIELD(uint32_t, self, 0x1c0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)obj, 0x34), self + 0x1c0);
    return CALL_THIS(0x43e140, self);
}
