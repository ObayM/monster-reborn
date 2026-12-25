#include "../types/canvas.h"
#include "../pixels.h"

/* the has_alpha byte of the canvas */
GAME_FN(0x496980, THISCALL, uint8_t, Canvas_HasAlpha, (Canvas *self)) {
    return self->has_alpha;
}
