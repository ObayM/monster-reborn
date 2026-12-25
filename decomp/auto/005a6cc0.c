#include "../types/duel.h"

/* The standby effect of Minor Goblin Official: each of its copies face up on the field costs the other
 * player 500 life, one spell place at a time. */

/* on to the next step of the phase's list of effects (the list wraps at 0x7f) */
static void List_Next(void) {
    uint32_t state = Duel_ListState;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = word ^ (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

GAME_FN(0x5a6cc0, CDECLCALL, uint32_t, Standby_MinorGoblinOfficial, (uint32_t player)) {
    uint32_t holder = 1 - player;

    if ((Duel_ListState & 0x7f00) >= 0x500) return 1;
    for (;;) {
        uint32_t state = Duel_ListState;
        uint32_t place = ((state >> 8) & 0x7f) + PLACE_SPELL;
        uint32_t card = PLACE_OF(holder, place)->card.id;

        if (CALL(Place_HasActive, holder, place, KIND_MINOR_GOBLIN_OFFICIAL)) {
            CALL(Event_ShowEffect, holder, card, place);
            CALL(Player_TakeDamage, player, 500);
            List_Next();
            return 0;
        }
        List_Next();
        if ((Duel_ListState & 0x7f00) >= 0x500) return 1;
    }
}
