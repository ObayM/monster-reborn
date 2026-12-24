#include "../decomp.h"

/* Updates a few global 16-bit state words from the two input words. */
GAME_FN(0x40ced0, CDECLCALL, uint32_t, sub_40ced0, (const uint16_t *p1, const uint16_t *p2)) {
    uint16_t w = GAME_VAR(uint16_t, 0x00a5506a);
    uint16_t intermediate = (uint16_t)((w & 0xff0d) | 0x000c);
    GAME_VAR(uint16_t, 0x00a5506a) = intermediate;

    uint16_t v1 = *p1;
    GAME_VAR(uint16_t, 0x00a55070) = v1;

    uint16_t b = GAME_VAR(uint16_t, 0x00a5506a);
    uint16_t v2 = *p2;
    GAME_VAR(uint16_t, 0x00a55072) = v2;

    uint16_t final_low = (uint16_t)((((uint32_t)(b & 0x00ff)) & 0x00fe) | 0x0001);
    GAME_VAR(uint16_t, 0x00a5506a) = final_low;

    return (uint32_t)p2;
}
