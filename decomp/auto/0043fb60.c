#include "../types/dialogs.h"

/* idle once neither button is still playing its press animation */
GAME_FN(0x43fb60, THISCALL, uint32_t, YesNoDialog_IsIdle, (YesNoDialog *self)) {
    return self->yes.press_time == 0 && self->no.press_time == 0;
}
