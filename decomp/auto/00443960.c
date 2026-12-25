#include "../types/net_peer.h"

/* thin forwarding wrapper: passes its object through to NetPeer_Close and reports success */
GAME_FN(0x443960, THISCALL, uint32_t, NetPeer_Reset, (NetPeer *peer)) {
    CALL(NetPeer_Close, peer);
    return 0;
}
