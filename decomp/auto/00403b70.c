#include "../types/bust_up.h"
#include "../types/duel.h"

/* Plays the reaction cut-in of the player this screen doesn't show. */
GAME_FN(0x403b70, CDECLCALL, uint32_t, BustUp_PlayLine08, (uint32_t player)) {
    uint32_t expected = SEATS.viewer ^ 1;

    if (player != expected) {
        return expected;
    }

    BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, sizeof(BustUpReaction));
    if (!reaction) {
        return CALL(DuelField_AddOverlay, 0);
    }
    uint32_t shown = CALL(BustUpReaction_Construct, reaction, STR(0x5eb5c0, "bust_up/reaction08.txt"), 0x10000030, 1);
    return CALL(DuelField_AddOverlay, shown);
}
