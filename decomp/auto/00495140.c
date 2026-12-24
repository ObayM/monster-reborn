#include "../decomp.h"

/* resets an object's vtable and releases its owned sub-object if flagged */
GAME_FN(0x495140, THISCALL, void, sub_495140, (void *self)) {
    uint32_t owned = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = 0x5dc0e8;
    if (owned != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL_CDECL(0x54a2d0, owned);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    FIELD(uint32_t, self, 0x4) = 0;
}
