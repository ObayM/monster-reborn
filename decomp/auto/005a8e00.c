#include "../decomp.h"

/* thin forwarding wrapper: passes its object through to Update_5a8d70 and reports success */
GAME_FN(0x5a8e00, THISCALL, uint32_t, sub_5a8e00, (void *self)) {
    CALL_THIS(AT_Update_5a8d70, self);
    return 0;
}
