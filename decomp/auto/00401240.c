#include "../decomp.h"

/* runs a check; if it succeeds (non-negative result), runs a follow-up step on the same object */
GAME_FN(0x401240, THISCALL, void, sub_401240, (void *self)) {
    if ((int32_t)CALL_THIS(0x401260, self) >= 0) {
        CALL_THIS(0x401970, self);
    }
}
