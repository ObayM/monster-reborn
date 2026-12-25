#include "../types/mouse.h"

/* Keeps the buttons even when the cursor is outside the window. */
GAME_FN(0x54afc0, THISCALL, void, Mouse_SetNoClip, (Mouse *self, uint32_t value)) {
    self->no_clip = (uint8_t)value;
}
