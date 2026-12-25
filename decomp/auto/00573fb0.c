#include "../decomp.h"

/* add a signed delta to a per-player 16-bit value, clamped to [0, 0xffff] */
GAME_FN(0x573fb0, CDECLCALL, void, Player_AddClamped16, (uint32_t player, int32_t delta)) {
    uint16_t *p = (uint16_t *)(Player_LifePoints + (player & 1) * 3396);
    int32_t v = (int32_t)*p + delta;
    if (delta >= 0) {
        if (v > 0xffff) v = 0xffff;
        *p = (uint16_t)v;
    } else {
        if (v < 0) v = 0;
        *p = (uint16_t)v;
    }
}
