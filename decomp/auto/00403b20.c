#include "../decomp.h"

/* loads the bust-up reaction resource selected by a global flag */
GAME_FN(0x403b20, CDECLCALL, void, BustUp_PlayLine02, (uint32_t param)) {
    uint32_t expected = ~(uint32_t)Duel_Seats & 1;

    if (param == expected) {
        uint32_t obj = CALL(Mem_Alloc, 0xbc);
        if (obj != 0) {
            uint32_t res = CALL(BustUpReaction_Construct, obj, STR(0x5eb5a8, "bust_up/reaction02.txt"), 0x10000040, 1);
            CALL(DuelField_AddOverlay, res);
        } else {
            CALL(DuelField_AddOverlay, 0);
        }
    }
}
