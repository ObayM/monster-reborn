#include "../decomp.h"

GAME_FN(0x571d70, CDECLCALL, uint32_t, Command_SetCounter, (void))
{
    uint8_t *card = (uint8_t *)(ADDR(Place_Card) + (GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15) * 0xd44 + Event_Arg1 * 0x90);
    if (FIELD(uint32_t, card, 0) & 0xfff) FIELD(uint16_t, card, 6) = (FIELD(uint16_t, card, 6) & 0xffc3) | (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 0xf) << 2;
    return Command_State &= ~0x4000u;
}
