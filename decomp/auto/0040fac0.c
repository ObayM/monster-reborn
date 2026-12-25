#include "../decomp.h"

/* calls two virtual getters and stores their low bytes into the two output pointers */
GAME_FN(0x40fac0, THISCALL, void, GameMouse_GetReleases, (void **self, uint8_t *out_a, uint8_t *out_b)) {
    uint32_t r;
    r = CALL_THIS(((uint32_t *)*self)[0x38 / 4], self);
    *out_a = (uint8_t)r;
    r = CALL_THIS(((uint32_t *)*self)[0x34 / 4], self);
    *out_b = (uint8_t)r;
}
