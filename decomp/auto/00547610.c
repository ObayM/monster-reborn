#include "../decomp.h"

/* one-time initialisation of the IME-enabled state */
GAME_FN(0x547610, CDECLCALL, uint32_t, Input_InitIME_547610, (void)) {
    if (GAME_VAR(uint32_t, 0xa3ee04) != 1) {
        GAME_VAR(uint32_t, 0xa3ee04) = 1;
        uint32_t h = CALL_CDECL(0x494020, 1);
        return CALL_STD(0x5c1ad0, h, 1);
    }
    return 1;
}
