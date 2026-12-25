#include "../types/display.h"

/* fades the back surface's colors down unless the fade level says no fade */
GAME_FN(0x4a9750, THISCALL, void, Display_ApplyFade, (Display *self, uint32_t arg)) {
    if (self->fade_level != 0x100) {
        CALL(Surface_FadeRect, &self->back, arg, 0);
    }
}
