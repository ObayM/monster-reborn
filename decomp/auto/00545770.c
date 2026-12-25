#include "../types/pace.h"

/* forgets how long the last frames slept */
GAME_FN(0x545770, THISCALL, void, Pace_ClearSlept, (Pace *self)) {
    self->slept = 0;
}
