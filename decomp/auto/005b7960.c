#include "../decomp.h"

/* 5b6690 for the player whose turn it is, then 5b77f0 for each of the five places */
GAME_FN(0x5b7960, CDECLCALL, uint32_t, Step_5b7960, (void))
{
    uint8_t step = GAME_VAR(uint8_t, 0xa579a2);
    if (step > 1) return 1;
    if (!step) { if (CALL_CDECL(0x5b6690, GAME_VAR(uint8_t, 0xa577fa) & 1)) return 0; GAME_VAR(uint8_t, 0xa579a1) = 0; } else for (; GAME_VAR(uint8_t, 0xa579a1) <= 4; GAME_VAR(uint8_t, 0xa579a1)++) if (CALL_CDECL(0x5b77f0, GAME_VAR(uint8_t, 0xa577fa) & 1, GAME_VAR(uint8_t, 0xa579a1), 1)) return 0;
    GAME_VAR(uint8_t, 0xa579a2)++;
    return 0;
}
