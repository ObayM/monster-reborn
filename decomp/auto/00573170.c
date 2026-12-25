#include "../cards.h"

/* a card from the banished cards goes to its owner's graveyard */
GAME_FN(0x573170, CDECLCALL, uint32_t, Command_BanishedToGrave, (void))
{
    uint32_t card = card_arg(1);
    uint32_t owner = card >> 12 & 1;
    uint32_t step = STEP;

    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) {
        CALL(Grave_AddCard, &card);
        return END_COMMAND();
    }

    CALL(Banished_RemoveCard, owner, &card);
    CALL(Card_Copy, &MOVING, &card);
    show_move(MOVING, owner | 0x805e, owner | 0x805c);
    return NEXT_STEP();
}
