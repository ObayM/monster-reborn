#include "../decomp.h"

/* zeroes 0x80 dwords starting at this+8 */
GAME_FN(0x548600, THISCALL, uint32_t, ClearArray_548600, (uint8_t *self)) {
    uint32_t *p = (uint32_t *)(self + 8);
    for (uint32_t i = 0x80; i != 0; i--) {
        *p++ = 0;
    }
    return 0;
}
