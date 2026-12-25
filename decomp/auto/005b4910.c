#include "../decomp.h"

/* Compares one of two array entries against the other plus 500 based on a flag bit. */
GAME_FN(0x5b4910, CDECLCALL, uint32_t, sub_5b4910, (uint8_t *param)) {
    uint32_t c = (uint32_t)(param[2] & 1);
    uint32_t a = (0xffffffffu - c) & 1u;
    const uint16_t *base = &GAME_VAR(uint16_t, Player_LifePoints);

    uint32_t v1 = (uint32_t)base[a * 0x6a2u];
    uint32_t v2 = (uint32_t)base[c * 0x6a2u];

    return (uint32_t)((int32_t)v1 < (int32_t)(v2 + 500u));
}
