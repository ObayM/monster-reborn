#include "../decomp.h"

/* releases an owned resource if marked owned, then optionally frees this object */
GAME_FN(0x482d60, THISCALL, uint32_t *, Managed_Destroy, (uint32_t *self, uint32_t flags)) {
    uint32_t owned = FIELD(uint32_t, self, 0x04);

    FIELD(uint32_t, self, 0x00) = STR(0x5dbb44, "`-H");

    if (owned != 0 && FIELD(uint8_t, self, 0x08) != 0) {
        CALL(sub_54a2d0, owned);
        FIELD(uint8_t, self, 0x08) = 0;
    }

    FIELD(uint32_t, self, 0x04) = 0;

    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, (uint32_t)self);
    }

    return self;
}
