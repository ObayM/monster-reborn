#include "../decomp.h"

/* forwards to a handler with the object stored at offset 0x0c, if present */
GAME_FN(0x443850, THISCALL, void, NetPeer_UnlockHostList, (void *self)) {
    void *target = (void *)FIELD(uint32_t, self, 0x0c);
    if (target != NULL) {
        CALL(Session_UnlockHosts, target);
    }
}
