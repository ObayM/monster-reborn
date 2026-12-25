#include "../decomp.h"

/* thin forwarding wrapper: passes its object through to NetPeer_Close and reports success */
GAME_FN(0x443960, THISCALL, uint32_t, NetPeer_Reset, (void *self)) {
    CALL(NetPeer_Close, self);
    return 0;
}
