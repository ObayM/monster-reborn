#include "../cards.h"

GAME_FN(0x573170, CDECLCALL, uint32_t, Command_BanishedToGrave, (void))
{
    uint32_t card = ARG(2) << 16 | ARG(1), owner = card >> 12 & 1, step;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) { CALL(Grave_AddCard, &card); return END_COMMAND(); }
    CALL(Banished_RemoveCard, owner, &card);
    CALL(Card_Copy, &MOVING, &card);
    show_move(MOVING, owner | 0x805e, owner | 0x805c);
    return NEXT_STEP();
}
