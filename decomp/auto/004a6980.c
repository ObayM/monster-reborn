#include "../decomp.h"

/* Down now and not in the update before. */
GAME_FN(0x4a6980, THISCALL, uint32_t, DirectKeyboard_IsPressed, (uint8_t *self, uint32_t param2)) {
    uint32_t shifted = FIELD(uint32_t, self, 4) << 8;
    uint8_t flag = self[shifted + param2 + 8];

    if ((flag & 0x80) == 0) {
        return shifted;
    }

    uint8_t value = self[(param2 - shifted) + 0x108];
    uint32_t bit = (uint8_t)(~value) >> 7;
    return shifted | bit;
}
