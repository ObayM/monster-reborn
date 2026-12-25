#include "../decomp.h"

GAME_FN(0x582520, CDECLCALL, uint32_t, Effect_CanRetarget, (uint8_t *card, uint32_t player, uint32_t i))
{
    if (!card || !(GAME_VAR(uint32_t, ADDR(Place_Card) + (player & 1) * 0xd44 + i * 0x90) & 0xfff)) return 0;
    if (CALL(Effect_GetTarget, card, 0) == ((i & 0xff) << 8 | (player & 0xff))) return 0;
    return CALL(Effect_IsTarget, card, player, i);
}
