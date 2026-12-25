#include "../cards.h"

GAME_FN(0x574ac0, CDECLCALL, uint32_t, Place_MoveLinkTo, (uint32_t place, uint32_t a))
{
    uint32_t player = place & 0xff, i = place >> 8 & 0xff, to = CALL(Place_AttachedTo, player, i), how = CALL(Place_KindOfOwnLink, player, i) & 0xffff;
    if ((to & 0xffff) == 0xffff) how = 1;
    else CALL(Place_DropLink, to & 0xff, to >> 8 & 0xff, place & 0xffff, 1);
    return CALL(Place_LinkCard, player, place, a, how);
}
