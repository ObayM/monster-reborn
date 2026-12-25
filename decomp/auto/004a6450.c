#include "../types/direct_input.h"

/* releases both stored IDirectInput interfaces (version 3 and 5) and clears each pointer */
GAME_FN(0x4a6450, THISCALL, uint32_t, DirectInput_ReleaseBoth, (DirectInput *self)) {
    uint32_t com = self->version3;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        self->version3 = 0;
    }
    com = self->version5;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        self->version5 = 0;
    }
    return 0;
}
