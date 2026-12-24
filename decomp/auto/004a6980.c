#include "../decomp.h"

/* indexed byte lookup that returns an 8-bit base or a 1-bit complemented flag */
GAME_FN(0x4a6980, THISCALL, uint32_t, sub_4a6980, (uint8_t *self, uint32_t param2)) {
    uint32_t shifted = FIELD(uint32_t, self, 4) << 8;
    uint8_t flag = self[shifted + param2 + 8];

    if ((flag & 0x80) == 0) {
        return shifted;
    }

    uint8_t value = self[(param2 - shifted) + 0x108];
    uint32_t bit = (uint8_t)(~value) >> 7;
    return shifted | bit;
}
