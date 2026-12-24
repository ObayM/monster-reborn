#include "../decomp.h"

/* loads the bust-up reaction resource selected by a global flag */
GAME_FN(0x403b20, CDECLCALL, void, LoadBustUpReaction_403b20, (uint32_t param)) {
    uint32_t expected = ~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c) & 1;

    if (param == expected) {
        uint32_t obj = CALL_CDECL(0x54a1d0, 0xbc);
        if (obj != 0) {
            uint32_t res = CALL_THIS(0x4166f0, obj, 0x5eb5a8, 0x10000040, 1);
            CALL_CDECL(0x44bad0, res);
        } else {
            CALL_CDECL(0x44bad0, 0);
        }
    }
}
