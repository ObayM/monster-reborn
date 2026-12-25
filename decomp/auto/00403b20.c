#include "../types/bust_up.h"

/* plays the second reaction line when it concerns the player not on the screen */
GAME_FN(0x403b20, CDECLCALL, void, BustUp_PlayLine02, (uint32_t player)) {
    if (player != (~Duel_Seats & 1)) return;

    BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, 0xbc);
    if (reaction) {
        uint32_t res = CALL(BustUpReaction_Construct, (uint8_t *)reaction, STR(0x5eb5a8, "bust_up/reaction02.txt"), 0x10000040, 1);
        CALL(DuelField_AddOverlay, res);
    } else {
        CALL(DuelField_AddOverlay, 0);
    }
}
