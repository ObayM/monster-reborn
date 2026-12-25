#include "../types/session.h"

GAME_FN(0x4012e0, THISCALL, uint32_t, Session_FindHosts, (Session *self, uint32_t arg1, const uint8_t *host)) {
    uint32_t result;

    self->searching = 1;
    CALL(Multibyte_CopyN, self->host_name, host, 0x103);

    result = CALL(Session_GetProviderCaps, self);
    if ((int32_t)result < 0)
        return result;

    result = CALL(Session_EnumHosts, self, arg1);
    if ((int32_t)result < 0)
        return result;
    return 0;
}
