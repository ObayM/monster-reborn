#include "../decomp.h"

GAME_FN(0x569c50, CDECLCALL, uint32_t, Field_CountKind, (uint32_t player, uint32_t kind))
{
    uint32_t n = 0;
    for (uint32_t i = 0; i < 11; i++) if ((uint16_t)CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + (player & 1) * 0xd44 + i * 0x90) & 0xfff) == (uint16_t)kind) n++;
    return n;
}
