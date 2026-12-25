#include "../types/pad.h"

/* Down now and not on the update before. The low byte is the answer, the rest carries the half. */
GAME_FN(0x5477d0, THISCALL, uint32_t, Buttons_IsPressed, (Buttons *buttons, uint32_t button)) {
    uint8_t *down = buttons->down[0];
    uint32_t now = buttons->current << 8;   /* this update's half of down, as a byte offset */
    if (down[now + button] == 0) {
        return now;
    }
    return now | (down[0x100 + button - now] == 0);
}
