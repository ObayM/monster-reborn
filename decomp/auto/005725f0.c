#include "../cards.h"

/* sends a card from the hand to the grave, or with ARG(3) out of the game */
GAME_FN(0x5725f0, CDECLCALL, uint32_t, Command_5725f0, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, away = ARG(3) & 1, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        if (!CALL(Table_FindAndRemove, player, &card)) return END_COMMAND();
        CALL(CopyWord_5675c0, &MOVING, &card);
        show_move(MOVING, player | 0x801a, ((0xe + away) | 0xc020) << 1 | player);
        return NEXT_STEP();
    }
    uint32_t busy = CALL(List_AnyPredicateTrue_44ba10);
    if (busy) return busy;
    if (away) CALL(CardRecord_Add, &MOVING, 0); else CALL(Card_AppendEntry, &MOVING);
    return END_COMMAND();
}
