#include "../decomp.h"

/* loads the bust-up reaction resource selected by a global flag */
GAME_FN(0x403b20, CDECLCALL, void, LoadBustUpReaction_403b20, (uint32_t param)) {
    uint32_t expected = ~(uint32_t)GAME_VAR(uint8_t, Duel_Seats) & 1;

    if (param == expected) {
        uint32_t obj = CALL(new_54a1d0, 0xbc);
        if (obj != 0) {
            uint32_t res = CALL(sub_4166f0, obj, STR(0x5eb5a8, "bust_up/reaction02.txt"), 0x10000040, 1);
            CALL(sub_44bad0, res);
        } else {
            CALL(sub_44bad0, 0);
        }
    }
}
