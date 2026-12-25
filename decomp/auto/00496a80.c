#include "../decomp.h"

/* creates the surface; if creation returns 0, fills the whole surface with color -1 */
GAME_FN(0x496a80, THISCALL, uint32_t, Surface_CreateAndClear, (uint8_t *self, int32_t width, int32_t height)) {
    uint32_t r = CALL(Surface_Create_496ab0, self, width, height);
    if (r == 0) {
        r = CALL(Surface_FillRect_4975e0, self, (int32_t)-1, 0);
    }
    return r;
}
