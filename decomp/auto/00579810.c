#include "../types/net.h"

/* over the network, the other side holds its triggers back too */
GAME_FN(0x579810, CDECLCALL, void, Trigger_Hold, (void)) {
    uint32_t state = Trigger_State;
    if (state & 0x8000)
        return;
    if (DUEL.phase.over_net && SEATS.viewer != DUEL.phase.player) {
        uint32_t hold = 1;
        CALL(Net_Send, NET_TRIGGER_HOLD, &hold, 2);
        return;
    }
    uint8_t low = (uint8_t)state;
    uint8_t changed = (uint8_t)((state + 1) ^ low);
    GAME_VAR(uint16_t, ADDR(Trigger_State)) ^= (uint16_t)changed;
    if (low == 0) {
        GAME_VAR(uint16_t, ADDR(Trigger_State)) &= 0x80ff;
        Chain_AskState &= 0xdfff;
    }
}
