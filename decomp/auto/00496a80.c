#include "../types/canvas.h"

/* creates the surface; if creation returns 0, fills the whole surface with color -1 */
GAME_FN(0x496a80, THISCALL, uint32_t, Canvas_CreateCleared, (Canvas *self, int32_t width, int32_t height)) {
    uint32_t result = CALL(Canvas_Create, self, width, height);
    if (result == 0) {
        result = CALL(Canvas_FillRect, self, (int32_t)-1, 0);
    }
    return result;
}
