#include "../types/summon.h"

/* Marks the summon as running; over the network the other screen has to run it too */
GAME_FN(0x5ad8c0, CDECLCALL, void, Summon_Start, (void)) {
    uint16_t state = Summon_State;
    uint32_t target = Summon_Target;
    GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) &= 0x8000;
    Summon_WasDefense &= 0xff00;
    /* going on again, keeping the kind and how far it is */
    state = (uint16_t)((state & 0xf01d) | 1);
    Summon_State = state;
    if ((target & 0x4000) || (GAME_VAR(uint8_t, ADDR(Summon_How)) & HOW_SPECIAL)) {
        CALL(Player_ChangeFlag, target & 1, PLAYER_FLAG_SUMMONED, 1);
        target = Summon_Target;
        state = Summon_State;
    }
    if (Duel_Phase & 0x10) {
        uint32_t other_player = (uint8_t)~Duel_Seats;
        if (((other_player & 1) ^ (target & 1)) == 0) {
            state = (uint16_t)(state | 2);
            Summon_State = state;
            CALL(Net_Send, 0xf05a, ADDR(Summon_Target), 0x14);
            Pending_Questions = Pending_Questions & 0xffffffbf;
        }
    }
}
