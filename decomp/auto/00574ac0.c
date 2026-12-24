#include "../cards.h"

/* passes a card on the table to 5749b0, after telling the card it belongs to with 574890 */
GAME_FN(0x574ac0, CDECLCALL, uint32_t, Send_574ac0, (uint32_t place, uint32_t a))
{
    uint32_t player = place & 0xff, i = place >> 8 & 0xff, to = CALL_CDECL(0x56fb40, player, i), how = CALL_CDECL(0x56fbc0, player, i) & 0xffff;
    if ((to & 0xffff) == 0xffff) how = 1;
    else CALL_CDECL(0x574890, to & 0xff, to >> 8 & 0xff, place & 0xffff, 1);
    return CALL_CDECL(0x5749b0, player, place, a, how);
}
