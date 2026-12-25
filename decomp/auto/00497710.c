#include "../types/canvas.h"

GAME_FN(0x497710, THISCALL, uint32_t, Canvas_GetKeyColor, (Canvas *self)) {
    return self->key_color;
}
