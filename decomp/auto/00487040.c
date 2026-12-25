#include "../types/place_marks.h"

/* true while the mark is held and its animation hasn't run past 0xf8 */
GAME_FN(0x487040, THISCALL, uint32_t, TributeMark_IsBusy, (TributeMark *self)) {
    return self->released != 0 && self->time < 0xf8;
}
