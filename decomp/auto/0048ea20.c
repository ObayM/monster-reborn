#include "../decomp.h"

/* runs a one-time initialization guarded by a flag byte */
GAME_FN(0x48ea20, CDECLCALL, void, InitOnce_48ea20, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f3410);
    if ((flags & 1) != 0)
        return;
    GAME_VAR(uint8_t, 0x5f3410) = (uint8_t)(flags | 1);
    CALL_THIS(0x496650, (void *)0x5f3418);
}
