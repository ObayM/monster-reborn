#include "../types/canvas.h"

/* whether the canvas has been loaded */
GAME_FN(0x4975d0, THISCALL, uint8_t, Canvas_IsLoaded, (Canvas *self)) {
    return self->loaded;
}
