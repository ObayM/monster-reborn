#include "../types/display.h"

/* walks the owner chain until it finds the game's stored window handle */
GAME_FN(0x4a9630, THISCALL, uint32_t, Display_OwnsWindow, (Display *self, uint32_t hwnd)) {
    uint32_t owner = WIN32(GetWindow, hwnd, 4); /* GW_OWNER */

    if (owner != self->window) {
        for (;;) {
            if (owner == 0) {
                return 0;
            }
            owner = WIN32(GetWindow, owner, 4); /* GW_OWNER */
            if (owner == self->window) {
                break;
            }
        }
    }
    /* original sets only AL, leaving the upper bits of the handle in EAX */
    return (owner & 0xffffff00u) | 1u;
}
