#include "../decomp.h"

/* registers a string on the object bound at self+0xc, notifies the owner object when successful */
GAME_FN(0x443860, THISCALL, int32_t, NetPeer_Join, (uint8_t *self, void *arg1, void *arg2)) {
    uint32_t bound;
    uint32_t u;
    int32_t res;

    bound = FIELD(uint32_t, self, 0xc);
    if (bound == 0)
        return (int32_t)0x80004005;

    FIELD(uint8_t, self, 0x41) = 0;
    bound = FIELD(uint32_t, self, 0xc);
    CALL(Multibyte_CopyN, bound + 0x48, arg1, 0x103);
    FIELD(uint8_t, (void *)bound, 0x14b) = 0;

    u = CALL(WinApp_GetCurrentWindow, arg2);
    bound = FIELD(uint32_t, self, 0xc);
    res = (int32_t)CALL(Session_Join, (void *)bound, u, arg2);
    if (res >= 0) {
        uint32_t vtbl = FIELD(uint32_t, self, 8);
        CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), (void *)(self + 8));
    }
    return res;
}
