#include "../decomp.h"

GAME_FN(0x5ad8c0, CDECLCALL, void, Summon_Start, (void)) {
    uint16_t ax = GAME_VAR(uint16_t, Summon_State);
    uint32_t ecx = GAME_VAR(uint32_t, Summon_Target);
    GAME_VAR(uint16_t, Summon_NegateStep) &= 0x8000;
    GAME_VAR(uint16_t, Summon_WasDefense) &= 0xff00;
    ax = (uint16_t)((ax & 0xf01d) | 1);
    GAME_VAR(uint16_t, Summon_State) = ax;
    if ((ecx & 0x4000) || (GAME_VAR(uint8_t, Summon_How) & 4)) {
        CALL(Player_ChangeFlag, ecx & 1, 0x10, 1);
        ecx = GAME_VAR(uint32_t, Summon_Target);
        ax = GAME_VAR(uint16_t, Summon_State);
    }
    if (GAME_VAR(uint8_t, Duel_Phase) & 0x10) {
        uint32_t dl = (uint8_t)~GAME_VAR(uint8_t, Duel_Seats);
        if (((dl & 1) ^ (ecx & 1)) == 0) {
            ax = (uint16_t)(ax | 2);
            GAME_VAR(uint16_t, Summon_State) = ax;
            CALL(Net_Send, 0xf05a, 0xa55080, 0x14);
            GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) & 0xffffffbf;
        }
    }
}
