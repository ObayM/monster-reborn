#include "../decomp.h"

/* sets locale flags, reads the user's default LCID and caches it in two globals */
GAME_FN(0x5c98d0, CDECLCALL, void, InitLocale_5c98d0, (void)) {
    GAME_VAR(uint16_t, 0xa53a50) |= 0x104;
    uint32_t lcid = CALL_STD(GAME_VAR(uint32_t, 0x5da100));
    GAME_VAR(uint32_t, 0xa53a54) = lcid;
    GAME_VAR(uint32_t, 0xa53a38) = lcid;
}
