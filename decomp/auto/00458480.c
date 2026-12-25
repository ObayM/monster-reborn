#include "../decomp.h"

/* returns 0x140 if flag at +0x18 is clear, else 0x280 - 72 * field(+0x14) */
GAME_FN(0x458480, THISCALL, uint32_t, BoardEffect_GetEndTime, (void *self)) {
    if (FIELD(uint8_t, self, 0x18) != 0) {
        uint32_t v = FIELD(uint32_t, self, 0x14);
        v = v + (v << 3);
        v = v << 3;
        return 0x280u - v;
    }
    return 0x140u;
}
