#include "../cards.h"

/* Copies the card named in the command's arguments onto its place on the table. */
GAME_FN(0x573da0, CDECLCALL, uint32_t, Command_SetCard, (void))
{
    uint32_t card = Event_Arg3 << 16 | Event_Arg2;
    uint32_t player = EVENTS.current.player, place = Event_Arg1 & 0xff;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Card_Copy, PLACE_OF(player, place), &card);
    return END_COMMAND();
}
