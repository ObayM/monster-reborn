#include "../cards.h"

/* turns a card's flag 0x100000 or 0x80000 on (and the other off), sends it from the table to where 56a600 puts it */
GAME_FN(0x5710f0, CDECLCALL, uint32_t, Command_5710f0, (void))
{
    uint32_t player = PLAYER, i = ARG(1), kind = ARG(2), step = STEP;
    if (step > 1) return step - 1;
    if (step) {
        uint32_t busy = CALL(List_AnyPredicateTrue_44ba10);
        return busy ? busy : END_COMMAND();
    }
    uint8_t *card = PLACE(player, i);
    if (!ID(card)) return END_COMMAND();
    if (kind == 0x11) { uint32_t *p = (uint32_t *)CALL(Card_At, player, i, 0); *p = (*p & ~0x80000u) | 0x100000; }
    if (kind == 0x12) { uint32_t *p = (uint32_t *)CALL(Card_At, player, i, 0); *p = (*p & ~0x100000u) | 0x80000; }
    CALL(CopyWord_5675c0, &MOVING, card);
    CALL(Place_MoveToBanished, player, i);
    show_move(MOVING, (i & 0xff) << 6 | player, (MOVING >> 12 & 1) | 0x805e);
    return NEXT_STEP();
}
