#include "../decomp.h"

/* constructor: runs the base constructor then installs this class's vtable */
GAME_FN(0x417f80, THISCALL, uint32_t *, sub_417f80, (uint32_t *self)) {
    CALL_THIS(0x549520, self);
    self[0] = 0x5da504;
    return self;
}
