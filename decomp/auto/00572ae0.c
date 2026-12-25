#include "../cards.h"

/* returns a card from the grave to the deck (cards of kind 2 go to the fusion deck) */
GAME_FN(0x572ae0, CDECLCALL, uint32_t, Command_572ae0, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP;
    if (step > 1) {
        CALL(MaskFlags_5674a0, &card);
        CALL_CDECL((uint16_t)CALL(sub_402740, MOVING & 0xfff) == 2 ? AT_CopyWordAndIncHigh_568d10 : 0x56cef0, player, &card);
        return END_COMMAND();
    }
    if (!step) NEXT_STEP();
    CALL(sub_56c870, player, &card);
    CALL(CopyWord_5675c0, &MOVING, &card);
    uint32_t owner = MOVING >> 12 & 1;
    uint16_t to = PILE_SPOT(owner, 0xb, COUNT(player, 4));
    if ((uint16_t)CALL(sub_402740, MOVING & 0xfff) == 2) to = owner | 0x58;
    show_move(MOVING, player | 0x805c, to);
    return NEXT_STEP();
}
