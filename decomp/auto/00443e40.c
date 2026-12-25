#include "../decomp.h"

GAME_FN(0x443e40, CDECLCALL, uint32_t, Net_SendPacket, (uint32_t a, uint32_t b)) {
    uint32_t r = CALL(SendPacket_443e60, GAME_VAR(uint32_t, 0x5f3234), a, b);
    return r & 0xff;
}
