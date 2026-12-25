#include "../decomp.h"

/* initializes state, runs a check, then validates a handle */
GAME_FN(0x4012e0, THISCALL, uint32_t, Session_FindHosts, (uint32_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t result;

    *(uint32_t *)((uint8_t *)self + 0x250) = 1;
    CALL(Multibyte_CopyN, (uint8_t *)self + 0x14c, arg2, 0x103);

    result = CALL(Session_GetProviderCaps, self);
    if ((int32_t)result < 0) {
        return result;
    }

    result = CALL(Session_EnumHosts, self, arg1);
    if ((int32_t)result < 0) {
        return result;
    }
    return 0;
}
