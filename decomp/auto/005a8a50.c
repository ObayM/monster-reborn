#include "../types/events.h"

/* end-of-turn steps, one per call: first the flags are cleared, then the next turn begins */
GAME_FN(0x5a8a50, CDECLCALL, uint32_t, TurnEnd_Run, (void)) {
    uint32_t player = Duel_Phase & 1;
    uint32_t step = (Duel_TurnStep >> 8) & 0xff;

    if (step <= 1) {
        CALL(Event_Post, EVENT_OF(player, step == 0 ? EVENT_CLEAR_TURN_FLAGS : EVENT_NEXT_TURN), 0, 0, 0);

        uint16_t word = Duel_TurnStep;
        Duel_TurnStep = (word & 0xff) | ((word + 0x100) & 0xff00);
    }
    return 0;
}
