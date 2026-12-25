#include "../decomp.h"

GAME_FN(0x444210, CDECLCALL, uint32_t, NetPeer_AmHost, (void)) {
    return FIELD(uint8_t, Net_Object, 0x41);
}
