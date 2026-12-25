#include "../types/duel.h"

/* loads a bust up reaction from a layout file and puts it on the duel field */
static uint32_t Add_BustUpReaction(uint32_t text, uint32_t sound)
{
    uint8_t *self = (uint8_t *)CALL(Mem_Alloc, 0xbc);
    if (!self) return CALL(DuelField_AddOverlay, 0);
    return CALL(DuelField_AddOverlay, CALL(BustUpReaction_Construct, self, text, sound, 1));
}

/* the reaction05 cut-in, shown when the turn count has left the window since the last one */
GAME_FN(0x403700, CDECLCALL, void, BustUp_OnTurn, (uint32_t player)) {
    if (player != !SEATS.viewer) return;
    uint32_t turn = GAME_VAR(uint32_t, ADDR(Duel_Turn)) & 0xffff;
    if ((int32_t)turn < BustUp_LastTurn || BustUp_LastTurn + 8 <= (int32_t)turn) {
        BustUp_LastTurn = turn;
        Add_BustUpReaction(STR(0x5eb578, "bust_up/reaction05.txt"), 0x10000041);
    }
}
