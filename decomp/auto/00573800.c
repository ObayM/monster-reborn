#include "../cards.h"

/* swaps two cards, one step at a time: the first argument's player gives card 1 from the hand and takes the other's card 2 */
GAME_FN(0x573800, CDECLCALL, uint32_t, Command_573800, (void))
{
    uint32_t player = PLAYER, other = 1 - player;
#define HAND(player) (Player_Hand + ((player) & 1) * SIDE)
    uint16_t from, to, last;
    switch (STEP) {
    case 0:
        CALL(sub_56cef0, player, HAND(other) + ARG(2) * 4);
        from = PILE_SPOT(other, 0xb, ARG(2));
        last = (COUNT(player, 4) & 0x3ff) - 1;
        to = PILE_SPOT(player, 0xb, last);
        show_move(1, from, to);
        break;
    case 1: CALL(EntryList_RemoveMatch, other, HAND(other) + ARG(2) * 4); break;
    case 2:
        CALL(sub_56cef0, other, HAND(player) + ARG(1) * 4);
        from = PILE_SPOT(player, 0xb, ARG(1));
        last = (COUNT(other, 4) & 0x3ff) - 1;
        to = PILE_SPOT(other, 0xb, last);
        show_move(1, from, to);
        break;
    case 3: CALL(EntryList_RemoveMatch, player, HAND(player) + ARG(1) * 4); break;
    default: return END_COMMAND();
    }
    return NEXT_STEP();
}
