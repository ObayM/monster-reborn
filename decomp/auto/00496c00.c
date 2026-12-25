#include "../types/canvas.h"

GAME_FN(0x496c00, THISCALL, uint32_t, Canvas_GetBounds, (Canvas *self)) {
    return (uint32_t)(uintptr_t)&self->clip_left;
}
