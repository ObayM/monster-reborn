#include "../decomp.h"

GAME_FN(0x5784a0, CDECLCALL, uint32_t, Player_LoseLife, (uint32_t player, int32_t n))
{
    if (!n) return 0;
    if (n > 0xffff) n = 0xffff;
    return CALL(Event_Post, player ? 0x8043 : 0x43, n, 0, 1);
}
