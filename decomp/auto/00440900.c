#include "../decomp.h"

/* updates a game object: if enabled and idle, nudges its position left/right and fires an event */
GAME_FN(0x440900, THISCALL, void, sub_440900, (uint8_t *self)) {
    uint32_t x, y;
    CALL_THIS(0x4880e0, self);
    if (FIELD(uint8_t, self, 0x19) != 0) return;
    if (FIELD(uint32_t, self, 0x14) != 0) return;
    if (CALL_THIS(0x5664a0, (void *)GAME_VAR(uint32_t, 0x5f33bc), 3) & 0xff) {
        x = FIELD(uint32_t, self, 0x1c) - 0x32;
    } else {
        if ((CALL_THIS(0x5664a0, (void *)GAME_VAR(uint32_t, 0x5f33bc), 4) & 0xff) == 0) return;
        x = FIELD(uint32_t, self, 0x1c) + 0x32;
    }
    y = (uint32_t)((int32_t)FIELD(uint32_t, self, 0x30) / 2) - 0x32 + FIELD(uint32_t, self, 0x20);
    CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), FIELD(uint32_t, self, 0x20), x, y);
    CALL_CDECL(0x44ef40, 0);
}
