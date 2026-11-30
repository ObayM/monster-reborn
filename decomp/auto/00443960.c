#include "../decomp.h"

/* thin forwarding wrapper: passes its object through to 0x4438d0 and reports success */
GAME_FN(0x443960, THISCALL, uint32_t, sub_443960, (void *self)) {
    CALL_THIS(0x4438d0, self);
    return 0;
}
