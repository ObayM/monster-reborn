#include "../cards.h"

/* plays a card from the hand to place ARG(3) of the table */
GAME_FN(0x572480, CDECLCALL, uint32_t, Command_572480, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP;
    int i = ARG(3);
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) { CALL(sub_568610, player, i, &MOVING, 0, 1); return END_COMMAND(); }
    if (!CALL(Table_FindAndRemove, player, &card)) return END_COMMAND();
    CALL(CopyWord_5675c0, &MOVING, &card);
    int row = i < 10 ? i / 5 * 5 : i;
    show_move(MOVING, player | 0x801a, ((i % 5 | 0xfe00) << 5 | (row & 0x1f)) << 1 | player);
    return NEXT_STEP();
}
