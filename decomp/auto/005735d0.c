#include "../cards.h"

GAME_FN(0x5735d0, CDECLCALL, uint32_t, Command_HandToDeck, (void))
{
    uint32_t player = PLAYER, index = ARG(1), step = STEP;
    if (step == 2) {
        CALL(Hand_CloseGaps, player);
        CALL_CDECL(ARG(2) ? AT_Deck_AddOnTop : AT_Deck_AddAtBottom, MOVING >> 12 & 1, &MOVING);
    }
    if (step > 1) return END_COMMAND();
    if (!step) NEXT_STEP();
    uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + player * SIDE + index * 4);
    CALL(Card_Copy, &MOVING, card);
    *card &= ~0xfffu;
    show_move(MOVING, SPOT(player, PLACE_HAND, index) | 0x8000, SPOT(MOVING >> 12, PLACE_DECK, !ARG(2)));
    return NEXT_STEP();
}
