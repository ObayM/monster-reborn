#include "../decomp.h"

/* runs a one-time initialization when bit 2 of a global flag is clear */
GAME_FN(0x540e00, CDECLCALL, void, sub_540e00, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f6da8);
    if ((flags & 2) == 0) {
        GAME_VAR(uint8_t, 0x5f6da8) = (uint8_t)(flags | 2);
        CALL(SharedRef_Dtor_45b760, 0x5f6dc0);
    }
}
