#include "../types/janken.h"

/* Applies one packet from the other player to the janken state. The returns keep whatever
 * the last helper left above the low byte of eax, so the expressions look odd on purpose. */
GAME_FN(0x461370, THISCALL, uint8_t, Janken_ReadNet, (Janken *self)) {
    uint16_t buf[16];
    uint32_t result, kind, value;

    result = CALL(Duel_IsNetGame);
    if (result == 0)
        return 1;
    if (self->net_done != 0)
        return (result & 0xffffff00u) | 1;
    result = CALL(NetPeer_HasBothPlayers);
    if (result == 0) {
        CALL(NetPeer_Disconnect);
        result = CALL(Net_SetLost);
        return result & 0xffffff00u;
    }
    result = CALL(Net_ReadPacket, buf);
    if (result == 0)
        return 1;
    kind = (uint32_t)buf[0] - JANKEN_MSG_READY;
    if (kind > 3)
        return (kind & 0xffffff00u) | 1;
    switch (kind) {
    case 0: /* JANKEN_MSG_READY */
        self->net_stage = 1;
        return 1;
    case 1: /* JANKEN_MSG_HAND */
        value = buf[1];
        self->other_requested = value % 3;
        return ((value / 3) & 0xffffff00u) | 1;
    case 2: /* JANKEN_MSG_TURN */
        value = buf[1];
        self->turn_choice = value;
        return (value & 0xffffff00u) | 1;
    default: /* JANKEN_MSG_DONE */
        self->net_stage = 7;
        self->net_done = 1;
        return 1;
    }
}
