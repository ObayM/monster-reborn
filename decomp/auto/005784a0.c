#include "../decomp.h"

/* sends message 0x43 with an amount of at most 0xffff */
GAME_FN(0x5784a0, CDECLCALL, uint32_t, Message43_5784a0, (uint32_t player, int32_t n))
{
    if (!n) return 0;
    if (n > 0xffff) n = 0xffff;
    return CALL(Event_Post_5b9170, player ? 0x8043 : 0x43, n, 0, 1);
}
