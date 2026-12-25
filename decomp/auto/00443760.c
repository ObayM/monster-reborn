#include "../types/net_peer.h"

/* The function DirectPlay calls, passes on to the peer. */
GAME_FN(0x443760, STDCALL, uint32_t, NetPeer_Callback, (uint32_t context, uint32_t kind, uint32_t message)) {
    NetPeer *peer = Net_Object;
    if (peer == NULL) {
        return 0;
    }
    return CALL(NetPeer_HandleMessage, peer, context, kind, message);
}
