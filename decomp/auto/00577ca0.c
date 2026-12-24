#include "../decomp.h"

/* does 576960 allow this one place */
GAME_FN(0x577ca0, CDECLCALL, uint32_t, Check_577ca0, (uint32_t card, uint32_t player, uint32_t place, uint32_t from, uint32_t a))
{
    uint32_t bit = 1u << (player * 16 + place & 31);
    return (CALL_CDECL(0x576960, card, bit, a, player != from ? 0x20000 : 0) & bit) != 0;
}
