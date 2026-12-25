#include "../decomp.h"

/* carries on whatever the other computer still waits for, one step per call */
GAME_FN(0x5a8e00, THISCALL, uint32_t, Pending_Run, (void *self)) {
    CALL_THIS(AT_Pending_RunNext, self);
    return 0;
}
