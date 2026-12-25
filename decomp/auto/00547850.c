#include "../types/pad.h"

/* the pad's button count */
GAME_FN(0x547850, THISCALL, uint32_t, Pad_GetButtonCount, (Pad *self)) {
    return self->button_count;
}
