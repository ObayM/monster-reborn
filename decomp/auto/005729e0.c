#include "../decomp.h"

/* the card found by key goes from wherever it lies to the top of its owner's deck */
GAME_FN(0x5729e0, CDECLCALL, uint32_t, Command_BringToDeckTop, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    uint32_t zone = Event_Arg1;
    uint32_t at = CALL(Card_FindLocation, GAME_VAR(uint16_t, ADDR(Event_Arg2)));
    if ((at >> 8 & 0xff) == zone) {
        uint32_t card = *(uint32_t *)CALL(Card_At, at & 0xff, zone, at >> 16);
        CALL(Deck_RemoveCard, player, &card);
        CALL(Deck_AddOnTop, player, &card);
        CALL(Command_RefreshDeckTop, player);
    }
    return Command_State &= ~0x4000u;
}
