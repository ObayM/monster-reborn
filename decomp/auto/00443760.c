#include "../decomp.h"

/* The function DirectPlay calls, passes on to the peer. */
GAME_FN(0x443760, STDCALL, uint32_t, NetPeer_Callback, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t g = (uint32_t)Net_Object;
    if (g != 0) {
        return CALL(NetPeer_HandleMessage, g, a, b, c);
    }
    return 0;
}
