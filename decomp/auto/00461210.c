#include "../types/janken.h"

/* Acts on the message itself when not playing over the network. */
GAME_FN(0x461210, THISCALL, void, Janken_Send, (Janken *self, int32_t msg)) {
    if (CALL(Duel_IsNetGame) == 0) {
        if (msg == JANKEN_MSG_READY) {
            self->net_stage = 1;
        } else if (msg == JANKEN_MSG_HAND) {
            int32_t other = CALL(Random_Next, ADDR(Rand_Twister)) % 3;
            int32_t mine = self->pick;
            int32_t diff;
            self->other_requested = other;
            if (other > mine) diff = other - mine;
            else diff = 3 - ((mine - other) % 3);
            if (self->rounds != 0 && diff % 3 == 0) {
                self->other_requested = CALL(Random_Next, ADDR(Rand_Twister)) % 3;
            }
            self->rounds++;
            self->turn_choice = CALL(Random_Next, ADDR(Rand_Twister)) & 1;
        } else if (msg == JANKEN_MSG_DONE) {
            self->net_stage = 7;
        }
        return;
    }

    uint16_t buf[2];
    buf[0] = (uint16_t)msg;
    switch (msg) {
    case JANKEN_MSG_READY:
    case JANKEN_MSG_DONE:
        CALL(Net_SendPacket, buf, 2);
        break;
    case JANKEN_MSG_HAND:
        buf[1] = (uint16_t)(self->pick % 3);
        CALL(Net_SendPacket, buf, 4);
        break;
    case JANKEN_MSG_TURN:
        buf[1] = (uint16_t)self->turn_choice;
        CALL(Net_SendPacket, buf, 4);
        break;
    }
}
