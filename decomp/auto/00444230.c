#include "../decomp.h"

/* thunk: forwards to NetPeer_Close with `this` set to the global at Net_Object */
GAME_FN(0x444230, CDECLCALL, uint32_t, NetPeer_Disconnect, (void)) {
    return CALL(NetPeer_Close, Net_Object);
}
