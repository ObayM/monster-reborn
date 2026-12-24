#include "../decomp.h"

/* how many of a player's 11 places on the table hold this card */
GAME_FN(0x569c50, CDECLCALL, uint32_t, CountKind_569c50, (uint32_t player, uint32_t kind))
{
    uint32_t n = 0;
    for (uint32_t i = 0; i < 11; i++) if ((uint16_t)CALL_CDECL(0x4022e0, GAME_VAR(uint16_t, 0xa55d74 + (player & 1) * 0xd44 + i * 0x90) & 0xfff) == (uint16_t)kind) n++;
    return n;
}
