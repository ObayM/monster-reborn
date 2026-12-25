#include "../decomp.h"

/* 0x140 while the flag at +0x18 is clear, once set 0x280 minus 72 times the counter at +0x14 */
GAME_FN(0x458480, THISCALL, uint32_t, BoardEffect_GetEndTime, (void *self)) {
    if (FIELD(uint8_t, self, 0x18)) {
        uint32_t steps = FIELD(uint32_t, self, 0x14);
        steps += steps << 3;
        return 0x280 - (steps << 3);
    }
    return 0x140;
}
