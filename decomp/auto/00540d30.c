#include "../decomp.h"

GAME_FN(0x540d30, THISCALL, uint32_t, CurrentDir_StaticInit, (void *self)) {
    CALL(CurrentDir_Construct, self);
    return CALL(CurrentDir_RegisterExit);
}
