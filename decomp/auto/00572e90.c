#include "../cards.h"

/* takes a card in the grave out of the game */
GAME_FN(0x572e90, CDECLCALL, uint32_t, Command_572e90, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        CALL(sub_56c870, player, &card);
        CALL(CopyWord_5675c0, &MOVING, &card);
        show_move(MOVING, player | 0x805c, player | 0x805e);
        return NEXT_STEP();
    }
    if (step > 2) return step - 2;
    uint32_t busy = CALL(List_AnyPredicateTrue_44ba10);
    if (busy) return busy;
    CALL(Banished_AddCard, &card, 0);
    return END_COMMAND();
}
