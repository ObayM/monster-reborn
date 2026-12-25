#include "../decomp.h"

GAME_FN(0x573cf0, CDECLCALL, uint32_t, Command_SetEffectReady, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, a = Event_Arg1, i = a + Event_Arg3, chosen = GAME_VAR(uint16_t, ADDR(Battle_State));
    uint8_t *card = (uint8_t *)(ADDR(Place_Card) + player * 0xd44 + i * 0x90);
    if (i > 10) card = (uint8_t *)(player == (chosen & 1) && a == (chosen >> 8 & 7) ? ADDR(Battle_AttackerCard) : 0xa578f4);
    FIELD(uint16_t, card, 6) = (FIELD(uint16_t, card, 6) & 0xfdff) | (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 1) << 9;
    return Command_State &= ~0x4000u;
}
