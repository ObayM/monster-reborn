#include "../types/duel.h"

/* moves the phase list's cursor (list_step) on by one */
static void AdvanceListStep(void) {
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

/* queues Tidal Dragon's effect for the next of the other side's places that has one ready */
GAME_FN(0x5a76e0, CDECLCALL, uint32_t, Standby_Tidal, (int32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) > 0x400)
        return 1;
    uint32_t other = 1 - (uint32_t)player;
    Player *side = PLAYER_OF(other);
    for (;;) {
        uint32_t place = (state >> 8) & 0x7f;
        Place *spot = &side->places[place];
        uint32_t id = spot->card.id;
        if (CALL(Place_HasActive, other, place, KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS)) {
            uint32_t from = (place & 0x1f) | (other << 15) | 0x20;
            CALL(Effect_Queue, from << 16 | (id & 0xffff), Card_Serial(spot->card.word), 0);
            AdvanceListStep();
            return 0;
        }
        AdvanceListStep();
        state = Duel_ListState;
        if ((state & 0x7f00) > 0x400)
            return 1;
    }
}
