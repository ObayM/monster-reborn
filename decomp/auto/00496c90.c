#include "../types/canvas.h"

GAME_FN(0x496c90, THISCALL, uint32_t, Canvas_GetDC, (Canvas *self)) {
    return self->dc;
}
