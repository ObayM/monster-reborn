#include "../types/pad.h"

/* the half of down this update reads and writes, as a byte pointer */
GAME_FN(0x547800, THISCALL, uint32_t, Buttons_GetCurrent, (Buttons *buttons)) {
    return (uint32_t)(uintptr_t)buttons->down[buttons->current];
}
