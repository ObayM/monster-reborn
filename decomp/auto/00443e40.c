#include "../decomp.h"

GAME_FN(0x443e40, CDECLCALL, uint32_t, Net_SendPacket, (uint32_t a, uint32_t b)) {
    uint32_t r = CALL(NetPeer_SendData, (uint32_t)Net_Object, a, b);
    return r & 0xff;
}
