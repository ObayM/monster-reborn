#include "../decomp.h"

/* Down now and not on the update before. */
GAME_FN(0x5477d0, THISCALL, uint32_t, Buttons_IsPressed, (uint8_t *self, uint32_t param)) {
    uint32_t eax = (*(uint32_t *)(self + 4) << 8) & 0xFFFFFFFFu;
    if (self[8 + (eax + param)] == 0) {
        return eax & 0xFFFFFF00u;
    }
    uint32_t edx = param - eax;
    uint8_t al = self[0x108 + edx];
    return (eax & 0xFFFFFF00u) | (uint32_t)(al == 0);
}
