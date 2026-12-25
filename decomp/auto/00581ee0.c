#include "../decomp.h"

GAME_FN(0x581ee0, CDECLCALL, uint32_t, CanUse_Exchange, (uint8_t *p, uint32_t unused, uint32_t value)) {
    uint32_t bit = p[2] & 1u;
    uint8_t *table = (uint8_t *)ADDR(Player_HandCount);
    uint32_t inv = (0xffffffffu - bit) & 1u;

    if (table[inv * 0xd44u] != 0) {
        uint8_t b = table[bit * 0xd44u];
        uint32_t diff = (uint32_t)b - value;
        if ((int32_t)diff > 0) {
            return 1;
        }
    }
    return 0;
}
