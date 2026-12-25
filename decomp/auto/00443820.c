#include "../decomp.h"

/* If this->field_0c is non-null, call Session_Close on it with the result of WinApp_GetCurrentWindow and return the result. */
GAME_FN(0x443820, THISCALL, uint32_t, NetPeer_StopSearch, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    if (obj != 0) {
        uint32_t arg = CALL(WinApp_GetCurrentWindow);
        return CALL(Session_Close, (void *)obj, arg);
    }
    return 0;
}
