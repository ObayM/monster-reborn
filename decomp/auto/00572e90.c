#include "../cards.h"

/* a card from the graveyard goes to its owner's banished cards */
GAME_FN(0x572e90, CDECLCALL, uint32_t, Command_GraveToBanished, (void))
{
    uint32_t card = card_arg(1);
    uint32_t player = PLAYER;
    uint32_t step = STEP;

    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        CALL(Grave_RemoveCard, player, &card);
        CALL(Card_Copy, &MOVING, &card);
        show_move(MOVING, player | 0x805c, player | 0x805e);
        return NEXT_STEP();
    }
    if (step > 2) return step - 2;

    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    CALL(Banished_AddCard, &card, 0);
    return END_COMMAND();
}
