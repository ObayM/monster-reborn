#include "../types/canvas.h"
#include "../pixels.h"

/* returns the address of the canvas's has_alpha byte */
GAME_FN(0x496990, THISCALL, uint32_t, Canvas_GetAlphaFlag, (Canvas *self)) {
    return (uint32_t)&self->has_alpha;
}
