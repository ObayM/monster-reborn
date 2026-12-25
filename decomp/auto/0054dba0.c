#include "../decomp.h"

/* forwards this to a helper, then tail-calls the finalizer */
GAME_FN(0x54dba0, THISCALL, uint32_t, SpareVector_StaticInit, (void *self)) {
    CALL(SpareVector_ConstructGlobal, self);
    return CALL(SpareVector_AtExit);
}
