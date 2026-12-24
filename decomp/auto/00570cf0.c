#include "../decomp.h"

/* ends a player's turn */
GAME_FN(0x570cf0, CDECLCALL, uint32_t, Command_570cf0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, 0xa550a0) >> 15, side = player * 0xd44;
    if ((GAME_VAR(uint32_t, 0xa54e5c) & 0x180) == 0x80) CALL_CDECL(0x413a90, player);
    for (uint32_t i = 0; i < 5; i++) if ((uint16_t)CALL_CDECL(0x4022e0, GAME_VAR(uint16_t, 0xa55d74 + side + i * 0x90) & 0xfff) == 0x538) GAME_VAR(uint8_t, 0xa55d7b + side + i * 0x90) |= 2;
    GAME_VAR(uint16_t, 0xa55d70 + side) = 0;
    CALL_CDECL(0x5a0d60, 0xa55d64, player, 0, 1);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
