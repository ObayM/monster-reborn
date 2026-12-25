#include "../decomp.h"

/* sets locale flags, reads the user's default LCID and caches it in two globals */
GAME_FN(0x5c98d0, CDECLCALL, void, Locale_SetUserDefault, (void)) {
    GAME_VAR(uint16_t, ADDR(Locale_MatchState)) |= 0x104;

    uint32_t lcid = WIN32(GetUserDefaultLCID);
    GAME_VAR(uint32_t, 0xa53a54) = lcid;
    GAME_VAR(uint32_t, 0xa53a38) = lcid;
}
