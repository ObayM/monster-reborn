#include "../decomp.h"

/* forwards this to a helper, then tail-calls the finalizer */
GAME_FN(0x54dba0, THISCALL, uint32_t, sub_54dba0, (void *self)) {
    CALL_THIS(0x54dbb0, self);
    return CALL_CDECL(0x54dbd0);
}
