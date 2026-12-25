#include "../cards.h"

GAME_FN(0x573800, CDECLCALL, uint32_t, Command_SwapHandCards, (void))
{
#define HAND(side) (ADDR(Player_Hand) + ((side) & 1) * SIDE)
    uint32_t player = PLAYER, other = 1 - player;
    uint16_t from, to, last;
    switch (STEP) {
    case 0:
        CALL(Hand_AddCard, player, HAND(other) + ARG(2) * 4);
        from = PILE_SPOT(other, PLACE_HAND, ARG(2));
        last = (COUNT(player, 4) & 0x3ff) - 1;
        to = PILE_SPOT(player, PLACE_HAND, last);
        show_move(1, from, to);
        break;
    case 1:
        CALL(Hand_RemoveCard, other, HAND(other) + ARG(2) * 4);
        break;
    case 2:
        CALL(Hand_AddCard, other, HAND(player) + ARG(1) * 4);
        from = PILE_SPOT(player, PLACE_HAND, ARG(1));
        last = (COUNT(other, 4) & 0x3ff) - 1;
        to = PILE_SPOT(other, PLACE_HAND, last);
        show_move(1, from, to);
        break;
    case 3:
        CALL(Hand_RemoveCard, player, HAND(player) + ARG(1) * 4);
        break;
    default:
        return END_COMMAND();
    }
    return NEXT_STEP();
}
