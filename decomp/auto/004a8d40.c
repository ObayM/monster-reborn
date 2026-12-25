#include "../types/display.h"

GAME_FN(0x4a8d40, THISCALL, uint8_t, Display_IsFullscreen, (Display *self)) {
    return self->fullscreen;
}
