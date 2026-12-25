#include "../decomp.h"

GAME_FN(0x5ad8c0, CDECLCALL, void, Summon_Start, (void)) {
    uint16_t ax = Summon_State;
    uint32_t ecx = Summon_Target;
    GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) &= 0x8000;
    Summon_WasDefense &= 0xff00;
    ax = (uint16_t)((ax & 0xf01d) | 1);
    Summon_State = ax;
    if ((ecx & 0x4000) || (GAME_VAR(uint8_t, ADDR(Summon_How)) & 4)) {
        CALL(Player_ChangeFlag, ecx & 1, 0x10, 1);
        ecx = Summon_Target;
        ax = Summon_State;
    }
    if (Duel_Phase & 0x10) {
        uint32_t dl = (uint8_t)~Duel_Seats;
        if (((dl & 1) ^ (ecx & 1)) == 0) {
            ax = (uint16_t)(ax | 2);
            Summon_State = ax;
            CALL(Net_Send, 0xf05a, ADDR(Summon_Target), 0x14);
            Pending_Questions = Pending_Questions & 0xffffffbf;
        }
    }
}
