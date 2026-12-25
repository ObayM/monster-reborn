#include "../types/surface.h"

/* creates the cleared surface at this+0x3d4 and marks the box as needing a redraw */
GAME_FN(0x47c180, THISCALL, uint32_t, JapaneseTextBox_CreateSurface, (uint8_t *self, uint32_t width, uint32_t height)) {
    uint32_t result = VCALL(self + 0x3d4, SURFACE_CREATE_CLEARED, width, height, 0);
    FIELD(uint8_t, self, 0x44e) = 1;
    return result;
}
