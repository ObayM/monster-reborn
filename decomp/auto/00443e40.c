#include "../decomp.h"

/* sends a block of bytes to the other player, returns whether it worked */
GAME_FN(0x443e40, CDECLCALL, uint32_t, Net_SendPacket, (uint32_t data, uint32_t length)) {
    uint32_t result = CALL(NetPeer_SendData, Net_Object, data, length);
    return result & 0xff;
}
