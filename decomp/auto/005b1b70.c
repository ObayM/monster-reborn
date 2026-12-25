#include "../decomp.h"

/* compares a 16-bit field against a per-flag table threshold and a lower bound */
GAME_FN(0x5b1b70, CDECLCALL, uint32_t, sub_5b1b70, (uint8_t *p)) {
    uint32_t flag = p[2] & 1u;
    uint32_t idx = (0xffffffffu - flag) & 1u;
    uint16_t si = *(uint16_t *)(p + 0x12);
    uint16_t threshold = *(uint16_t *)((uint8_t *)Player_LifePoints + idx * 0xd44u);

    if (si >= threshold) {
        return 1u;
    }
    return (uint32_t)(*(uint16_t *)(p + 0x10) >= si);
}
