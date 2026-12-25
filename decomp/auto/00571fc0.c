#include "../cards.h"

GAME_FN(0x571fc0, CDECLCALL, uint32_t, Command_DiscardDeck, (void))
{
    uint32_t player = PLAYER, count = ARG(1), away = ARG(2), mark = ARG(3), step = STEP, state;
    if (step == 0) {
        state = (STATE & ~0x3f80u) | (count & 0x7f) << 7;
        STATE = state;
        return state & 0x3f80 ? NEXT_STEP() : END_COMMAND();
    }
    if (step == 1) {
        if (!CALL(Deck_TakeAt, player, 0, &MOVING)) return END_COMMAND();
        if (mark) MOVING |= 0x400000;
        show_move(MOVING, player | 0x801a, ((away ? 0xf : 0xe) | 0xc020) << 1 | (MOVING >> 12 & 1));
        return NEXT_STEP();
    }
    if (step > 2) { END_COMMAND(); return count; }
    if (away) CALL(Banished_AddCard, &MOVING, 0); else CALL(Grave_AddCard, &MOVING);
    state = STATE;
    STATE = (state & ~0x3f80u) | (((state & ~0x7fu) - 1) & 0x3f80);
    return GO_TO_STEP(STATE & 0x3f80 ? STATE - 1 : STATE + 1);
}
