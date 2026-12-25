#include "../types/duel.h"

/* the standby list moves on one place: the step counter in bits 8 to 14 of Duel_ListState counts up */
static void Standby_NextStep(void) {
    uint32_t state = Duel_ListState;
    uint32_t changed = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(word ^ changed);
}

/* Graverobber's Retribution: in the standby phase, each of the player's spells and traps deals the other
 * player 100 damage for every one of their own monsters that is banished */
GAME_FN(0x5A6630, CDECLCALL, uint32_t, Standby_GraverobbersRetribution, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) == 0) {
        /* the card sits among the spells and traps, so the first run starts at step 5 = place 5 */
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((state & 0x85ff) | 0x0500);
        state = Duel_ListState;
    }
    if ((state & 0x7f00) >= 0x0a00) {
        return 1;
    }

    /* the player's table offset has to survive the calls, so it is kept in a slot of the original frame */
    uint32_t player_offset = (player & 1) * 0xd44;
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *slot = player_offset;

    do {
        uint32_t place = (state >> 8) & 0x7f;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + player_offset + place * 0x90) & 0xfff;

        if (CALL(Place_HasActive, player, place, KIND_GRAVEROBBERS_RETRIBUTION)) {
            uint32_t count = CALL(Banished_CountMonsters, 1 - player, 1);
            if (count != 0) {
                CALL(Event_ShowEffect, player, card, place);
                CALL(Player_TakeDamage, 1 - player, count * 100);
                Standby_NextStep();
                return 0;
            }
            player_offset = *slot;
        }

        Standby_NextStep();
        state = Duel_ListState;
    } while ((state & 0x7f00) < 0x0a00);

    return 1;
}
