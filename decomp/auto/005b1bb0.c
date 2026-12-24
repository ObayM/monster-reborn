#include "../decomp.h"

/* does 598b50 accept one of the opponent's face-up spells or traps */
GAME_FN(0x5b1bb0, CDECLCALL, uint32_t, Check_5b1bb0, (uint8_t *card))
{
    for (uint32_t i = 5; i < 10; i++) { uint32_t opponent = 1 - (card[2] & 1); uint8_t *there = (uint8_t *)(0xa55d74 + opponent * 0xd44 + i * 0x90); uint32_t id = FIELD(uint32_t, there, 0) & 0xfff; if (id && there[6] & 2 && CALL_CDECL(0x598b50, opponent, i, id)) return 1; }
    return 0;
}
