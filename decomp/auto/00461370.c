#include "../decomp.h"

/* handles a network/message event: reads a message and updates state fields in the object */
GAME_FN(0x461370, THISCALL, uint8_t, Janken_ReadNet, (uint32_t *self_)) {
    uint8_t *self = (uint8_t *)self_;
    uint16_t buf[16];
    uint32_t r, idx, v;

    r = CALL(Duel_IsNetGame);
    if (r == 0) {
        return 1;
    }
    if (FIELD(uint8_t, self, 0xdc) != 0) {
        return (r & 0xffffff00u) | 1;
    }
    r = CALL(NetPeer_HasBothPlayers);
    if (r == 0) {
        CALL(NetPeer_Disconnect);
        r = CALL(Net_SetLost);
        return r & 0xffffff00u;
    }
    r = CALL(Net_ReadPacket, buf);
    if (r == 0) {
        return 1;
    }
    idx = (uint32_t)buf[0] - 0xfc64u;
    if (idx > 3) {
        return (idx & 0xffffff00u) | 1;
    }
    switch (idx) {
    case 0:
        FIELD(uint32_t, self, 0xa4) = 1;
        return 1;
    case 1:
        v = buf[1];
        FIELD(uint32_t, self, 0xcc) = v % 3;
        return ((v / 3) & 0xffffff00u) | 1;
    case 2:
        v = buf[1];
        FIELD(uint32_t, self, 0xd8) = v;
        return (v & 0xffffff00u) | 1;
    default:
        FIELD(uint32_t, self, 0xa4) = 7;
        FIELD(uint8_t, self, 0xdc) = 1;
        return 1;
    }
}
