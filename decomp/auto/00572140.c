#include "../cards.h"

/* takes ARG(1) cards off the top of the deck, one at a time, and gives each to 56c640 */
GAME_FN(0x572140, CDECLCALL, uint32_t, Command_572140, (void))
{
    uint32_t player = PLAYER, step = STEP, state;
    if (step == 0) {
        STATE = (STATE & ~0x3f80u) | (ARG(1) & 0x7f) << 7;
        return STATE & 0x3f80 ? NEXT_STEP() : END_COMMAND();
    }
    if (step == 1) {
        if (!CALL(List_RemoveAt, player, 0, &MOVING)) return END_COMMAND();
        show_move(MOVING, player | 0x801a, player | 0x805e);
        return NEXT_STEP();
    }
    if (step > 2) return step - 2;
    uint32_t busy = CALL(List_AnyPredicateTrue_44ba10);
    if (busy) return busy;
    CALL(Banished_AddCard, &MOVING, 0);
    state = STATE;
    STATE = (state & ~0x3f80u) | (((state & ~0x7fu) - 1) & 0x3f80);
    return STATE & 0x3f80 ? GO_TO_STEP(STATE - 1) : END_COMMAND();
}
