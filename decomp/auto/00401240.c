#include "../decomp.h"

/* runs a check; if it succeeds (non-negative result), runs a follow-up step on the same object */
GAME_FN(0x401240, THISCALL, uint32_t, sub_401240, (void *self)) {
    uint32_t r = CALL_THIS(0x401260, self);
    if ((int32_t)r >= 0) r = CALL_THIS(0x401970, self);
    return r;
}
