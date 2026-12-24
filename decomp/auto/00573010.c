#include "../cards.h"

/* turns the top card of the fusion deck over to the hand (or to pile 0xc for the cards 567ad0 knows) */
GAME_FN(0x573010, CDECLCALL, uint32_t, Command_573010, (void))
{
    uint32_t player = PLAYER;
    if (STEP) return STATE & 0xff;
    uint16_t *count = &COUNT(player, 6);
    if (!(*count & 0xff)) return END_COMMAND();
    CALL_CDECL(0x5675c0, &MOVING, CALL_CDECL(0x5700f0, player, 0xe, (*count & 0xff) - 1));
    uint16_t from = SPOT(player, 0xe, *count - 1) | 0x8000;
    uint32_t place = CALL_CDECL(0x567ad0, MOVING & 0xfff) ? 0xc : 0xd;
    CALL_CDECL(0x570790, player, 0xe, (*count & 0xff) - 1);
    CALL_CDECL(0x5708d0, player, place, 0, &MOVING);
    return show_move(MOVING, from, SPOT(player, place, 0));
}
