#include "../types/duel_list.h"

/* after the usual update, has the mouse react when a part of the bar was reported */
GAME_FN(0x475430, THISCALL, uint32_t, WarningScrollBar_Update, (ScrollBar *self)) {
    uint32_t result = CALL(ScrollBar_Update, self);
    if (self->reported_part != 0) {
        VCALL(Mouse_Object, 0x18);
    }
    return result;
}
