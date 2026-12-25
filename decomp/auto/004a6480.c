#include "../types/direct_input.h"

/* One interface for version 3 and one for version 5. */
GAME_FN(0x4a6480, THISCALL, uint32_t, DirectInput_CreateBoth, (DirectInput *self)) {
    CALL(DirectInput_ReleaseBoth, self);
    CALL(DirectInput_CreateVersion, self, &self->version3, 0x300);
    CALL(DirectInput_CreateVersion, self, &self->version5, 0x500);
    return 0;
}
