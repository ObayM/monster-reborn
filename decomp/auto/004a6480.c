#include "../decomp.h"

/* One interface for version 3 and one for version 5. */
GAME_FN(0x4a6480, THISCALL, uint32_t, DirectInput_CreateBoth, (void *self)) {
    CALL(DirectInput_ReleaseBoth, self);
    CALL(DirectInput_CreateVersion, self, (uint32_t)((char *)self + 4), 0x300);
    CALL(DirectInput_CreateVersion, self, (uint32_t)((char *)self + 8), 0x500);
    return 0;
}
