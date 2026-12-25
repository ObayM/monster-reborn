#include "../decomp.h"

/* builds a small request record from (a, b, c) and passes it to FUN_0057e650 */
GAME_FN(0x57ed20, CDECLCALL, uint32_t, sub_57ed20, (uint32_t a, uint32_t b, uint32_t c)) {
    uint16_t loc[10];
    uint32_t v;
    uint16_t t;
    int i;
    for (i = 0; i < 10; i++) loc[i] = 0;
    loc[0] = (uint16_t)c;
    loc[1] = (uint16_t)((a & 1) | ((b & 0x1f) << 1));
    v = GAME_VAR(uint32_t, Place_Card + (a & 1) * 0xd44 + b * 0x90);
    t = (uint16_t)(((((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5) & 0x1fe0);
    loc[2] = t;
    return CALL(Effect_CanUseSet, (uint32_t)loc, 0);
}
