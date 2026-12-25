#include "../types/frame_hook.h"

/* Calls the drawing method with the display's back surface. */
GAME_FN(0x549060, THISCALL, uint32_t, Hook_DrawOnDisplay, (Hook *self, uint32_t value)) {
    return VCALL(self, HOOK_DRAW, value + 0x120);
}
