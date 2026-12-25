#include "../decomp.h"

/* Thunk: closes the connection of the global Net_Object. */
GAME_FN(0x444230, CDECLCALL, uint32_t, NetPeer_Disconnect, (void)) {
    return CALL(NetPeer_Close, Net_Object);
}
