#include "../decomp.h"

/* sets a field on an owned object then forwards to two helpers */
GAME_FN(0x4437f0, THISCALL, uint32_t, NetPeer_FindHosts, (void *self, uint32_t param_2, uint32_t param_3)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    uint32_t r;

    if (obj == 0) {
        return 0;
    }
    FIELD(uint32_t, obj, 0x44) = param_3;
    r = CALL(WinApp_GetCurrentWindow, param_2);
    return CALL(Session_FindHosts, obj, r, param_2);
}
