#include "../decomp.h"

/* 577990 on the attacking monster if it's still the same one */
GAME_FN(0x58d5e0, CDECLCALL, uint16_t, Effect_58d5e0, (uint8_t *card))
{
    uint32_t chosen = GAME_VAR(uint16_t, Battle_Fighters + (GAME_VAR(uint8_t, Duel_Phase) & 1) * 16), player = chosen & 1, i = chosen >> 1 & 7;
    if (chosen & 0x10) return 0;
    uint32_t there = GAME_VAR(uint32_t, Place_Card + player * 0xd44 + i * 0x90);
    if ((there >> 12 & 1) + (there >> 24 & 0x7f) * 2 == chosen >> 8) CALL(Place_ReturnToHandBy, card, player, i);
    return 0;
}
