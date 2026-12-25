#include "../cards.h"

/* puts a card that's out of the game back into its owner's grave */
GAME_FN(0x573170, CDECLCALL, uint32_t, Command_573170, (void))
{
    uint32_t card = ARG(2) << 16 | ARG(1), owner = card >> 12 & 1, step;
    card = (card & 0xfffff000) | (CALL(Card_GetIntID, card & 0xfff) & 0xfff);
    step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) { CALL(Card_AppendEntry, &card); return END_COMMAND(); }
    CALL(Table_Lookup_56cd20, owner, &card);
    CALL(CopyWord_5675c0, &MOVING, &card);
    show_move(MOVING, owner | 0x805e, owner | 0x805c);
    return NEXT_STEP();
}
