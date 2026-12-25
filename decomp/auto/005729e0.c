#include "../decomp.h"

/* moves a card to the player's hand by 5690d0 and 568c00, if it's still in the same pile */
GAME_FN(0x5729e0, CDECLCALL, uint32_t, Command_5729e0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15, i = GAME_VAR(uint16_t, Event_Arg1), card;
    uint32_t at = CALL(Card_FindLocation, GAME_VAR(uint16_t, Event_Arg2));
    if ((at >> 8 & 0xff) == i) { card = *(uint32_t *)CALL(Card_At, at & 0xff, i, at >> 16); CALL(Table_FindAndRemove, player, &card); CALL(Stack_Push, player, &card); CALL(sub_408b20, player); }
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
