#include "../types/duel.h"

/* 1 unless the deck has no Rapid-Fire Magician to come and the 1500 taken would hurt too much */
GAME_FN(0x5b1e00, CDECLCALL, uint32_t, Cpu_WantsSebeksBlessing, (uint8_t *p))
{
    if ((int32_t)CALL(Cpu_CheckRapidFireMagician, p[2] & 1) < 2) {
        uint32_t player = p[2] & 1;
        if (PLAYER_OF(player)->life > 1000 && *(uint16_t *)(p + 0x10) < 1500) return 0;
    }
    return 1;
}
