#include "../decomp.h"

/* Keeps the buttons even when the cursor is outside the window. */
GAME_FN(0x54afc0, THISCALL, void, Mouse_SetNoClip, (uint8_t *self, uint32_t value)) {
    self[8] = (uint8_t)value;
}
