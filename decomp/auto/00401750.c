#include "../decomp.h"

/* resets part of the object after calling an init helper */
GAME_FN(0x401750, THISCALL, uint32_t, Session_Reset, (void *self, uint32_t arg)) {
    CALL(Session_ClearHosts, self);
    FIELD(uint32_t, self, 0x274) = 0;
    FIELD(uint32_t, self, 0x250) = 0;
    return 0;
}
