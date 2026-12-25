#include "../types/canvas.h"

/* Fills the whole surface (rect NULL) with color -1 on the object stored at this->0x08 */
GAME_FN(0x45b2e0, THISCALL, uint32_t, Holder_FillWhite, (uint8_t *self, int32_t *rect)) {
    return CALL(Canvas_FillRect, FIELD(Canvas *, self, 8), -1, rect);
}
