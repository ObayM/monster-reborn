#include "../decomp.h"

/* creates the surface; if creation returns 0, fills the whole surface with color -1 */
GAME_FN(0x496a80, THISCALL, uint32_t, Canvas_CreateCleared, (uint8_t *self, int32_t width, int32_t height)) {
    uint32_t r = CALL(Canvas_Create, self, width, height);
    if (r == 0) {
        r = CALL(Canvas_FillRect, self, (int32_t)-1, 0);
    }
    return r;
}
