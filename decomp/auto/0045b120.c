#include "../types/canvas.h"

/* forwards two output parameters to the Canvas held at this+8 */
GAME_FN(0x45b120, THISCALL, uint32_t, Holder_GetSize, (void *self, uint32_t *out_width, uint32_t *out_height)) {
    Canvas *canvas = FIELD(Canvas *, self, 8);
    return CALL(Canvas_GetSize, canvas, out_width, out_height);
}
