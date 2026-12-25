#include "../types/duel.h"

/* the standby list moves on one place: the step counter in bits 8 to 14 of Duel_ListState counts up */
static void Standby_NextStep(void) {
    uint32_t state = Duel_ListState;
    uint32_t changed = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(word ^ changed);
}

/* Burning Land: the player who owns the card loses 500 life points in each standby phase */
GAME_FN(0x5A6760, CDECLCALL, uint32_t, Standby_BurningLand, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) >= 0x0a00) {
        return 1;
    }

    do {
        /* the spell and trap zones of the two players one after the other */
        uint32_t step = (state >> 8) & 0x7f;
        uint32_t place = step % 5 + 5;
        uint32_t owner = (step / 5) ^ player;
        uint32_t card = PLACE_OF(owner, place)->card.id;

        if (CALL(Place_HasActive, owner, place, 0x51f)) {
            CALL(Event_ShowEffect, owner, card, place);
            CALL(Player_TakeDamage, player, 500);
            Standby_NextStep();
            return 0;
        }

        Standby_NextStep();
        state = Duel_ListState;
    } while ((state & 0x7f00) < 0x0a00);

    return 1;
}
