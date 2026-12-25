#include "../decomp.h"

GAME_FN(0x5b1bb0, CDECLCALL, uint32_t, Cpu_WantsCollectedPower, (uint8_t *card))
{
    for (uint32_t i = 5; i < 10; i++) { uint32_t opponent = 1 - (card[2] & 1); uint8_t *there = (uint8_t *)(ADDR(Place_Card) + opponent * 0xd44 + i * 0x90); uint32_t id = FIELD(uint32_t, there, 0) & 0xfff; if (id && there[6] & 2 && CALL(Card_IsLasting, opponent, i, id)) return 1; }
    return 0;
}
