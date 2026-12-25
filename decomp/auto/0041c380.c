#include "../types/duel_list.h"

/* the scroll position, or 0 while the bar is hidden */
GAME_FN(0x41c380, THISCALL, uint32_t, ScrollBar_GetValue, (ScrollBar *self)) {
    if (!self->shown) {
        return 0;
    }
    return (uint32_t)self->value;
}
