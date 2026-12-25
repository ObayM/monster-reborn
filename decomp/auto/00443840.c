#include "../decomp.h"

/* returns the object at offset 0xc after passing it to the handler, or zero if absent */
GAME_FN(0x443840, THISCALL, uint32_t, NetPeer_LockHostList, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    if (obj != 0) {
        return CALL(Session_LockHosts, obj);
    }
    return 0;
}
