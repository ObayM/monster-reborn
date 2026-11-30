#include "../decomp.h"

/* constructor: base init, sets vtable and two fields, then calls an init helper */
GAME_FN(0x547bf0, THISCALL, void *, sub_547bf0_547bf0, (void *self, uint32_t a, uint32_t b)) {
    CALL_THIS(0x547780, self);
    FIELD(uint32_t, self, 0x224) = a;
    FIELD(uint32_t, self, 0) = 0x5dc938;
    FIELD(uint32_t, self, 0x210) = b;
    CALL_THIS(0x547cf0, self);
    return self;
}
