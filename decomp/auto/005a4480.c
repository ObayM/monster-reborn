#include "../types/duel.h"

/* Puts one active Susa Soldier of this player back into its owner's hand, 1 when none is left. */

/* steps the phase's list on to its next entry: bits 8 to 14 count up and wrap round */
static void ListState_Next(void) {
    uint32_t state = Duel_ListState;
    uint32_t next = ((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)next;
}

GAME_FN(0x5a4480, CDECLCALL, uint32_t, EndPhase_SusaSoldier, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    while ((state & 0x7f00) <= 0x400) {
        uint32_t place = (state >> 8) & 0x7f;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44) & 0xfff;
        if (CALL(Place_HasActive, player, place, KIND_SUSA_SOLDIER)) {
            CALL(Event_ShowEffect, player, card, place);
            CALL(Place_ReturnToHand, player, place, 0, 0);
            ListState_Next();
            return 0;
        }
        ListState_Next();
        state = Duel_ListState;
    }
    return 1;
}
