#include "../types/duel.h"

/* 1 when the effect's amount reaches the other player's life, or beats the effect's own low word */
GAME_FN(0x5b1b70, CDECLCALL, uint32_t, Cpu_WantsLegendaryKnight, (uint8_t *p))
{
    uint32_t player = p[2] & 1;
    uint16_t amount = *(uint16_t *)(p + 0x12);
    uint16_t life = PLAYER_OF(1 - player)->life;

    if (amount >= life) return 1;
    return *(uint16_t *)(p + 0x10) >= amount;
}
