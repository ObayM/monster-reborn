#include "../types/canvas.h"

GAME_FN(0x496c80, THISCALL, void, Canvas_SetUseDib, (Canvas *self, uint8_t value)) {
    self->use_dib = value;
}
