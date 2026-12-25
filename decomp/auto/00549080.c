#include "../types/frame_hook.h"

/* forwards a pointer (or, if null, a null argument) to the virtual method at vtable offset 0x10 */
GAME_FN(0x549080, THISCALL, uint32_t, Hook_DrawOnDisplaySurface, (Hook *self, uint32_t param)) {
    return VCALL(self, HOOK_DRAW, param ? param + 4 : 0);
}
