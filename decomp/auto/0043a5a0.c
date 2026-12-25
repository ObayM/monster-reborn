#include "../types/popup.h"

GAME_FN(0x43a5a0, THISCALL, void, Popup_SetSize, (Popup *self, uint32_t width, uint32_t height)) {
    self->width = width;
    self->height = height;
}
