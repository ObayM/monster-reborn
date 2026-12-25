#include "../decomp.h"

/* something happened that cards may answer to */
GAME_FN(0x598590, CDECLCALL, void, Trigger_Post, (uint32_t player, uint32_t kind, uint32_t places)) {
    uint8_t flags = Duel_Phase;
    if ((flags & 0x10) && ((((uint8_t)~Duel_Seats) ^ flags) & 1) == 0) {
        uint16_t packet[4];
        packet[1] = (uint16_t)kind;
        packet[2] = (uint16_t)places;
        packet[0] = (uint16_t)player;
        packet[3] = (uint16_t)(places >> 16);
        CALL(Net_Send, 0xf057, (uint32_t)(uintptr_t)packet, 8);
        return;
    }
    {
        uint32_t state = Trigger_State;
        if (state & 0x8000)
            return;
        if ((state & 0xff) == 0) {
            state &= 0x81ff;
            state |= 0x100;
            Trigger_Kinds = (uint8_t)kind;
            GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)state;
            Trigger_Places = places;
        } else {
            uint32_t idx;
            if ((uint16_t)(state & 0x7f00) > 0xf00)
                idx = 0xf;
            else
                idx = (state >> 8) & 0x7f;
            GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + idx) = (uint8_t)kind;
            GAME_VAR(uint32_t, ADDR(Trigger_Places) + idx * 4) = places;
            uint32_t old = Trigger_State;
            uint32_t changed = (((old & 0xff00) + 0x100) ^ old) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Trigger_State)) =
                (uint16_t)(GAME_VAR(uint16_t, ADDR(Trigger_State)) ^ (uint16_t)changed);
        }
        uint32_t asker = player & 1;
        uint32_t kept = GAME_VAR(uint32_t, ADDR(Chain_AskState)) & 0xa01f;
        uint32_t ask_state = ((((asker | 2) << 1) | asker) << 11) | kept;
        Chain_AskState = (uint16_t)ask_state;
    }
}
