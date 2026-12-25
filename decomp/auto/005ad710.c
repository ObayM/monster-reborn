#include "../decomp.h"

/* the other computer started it */
GAME_FN(0x5ad710, CDECLCALL, void, Summon_StartReceived, (void)) {
    uint16_t ax = GAME_VAR(uint16_t, Summon_State);
    GAME_VAR(uint16_t, Summon_NegateStep) = GAME_VAR(uint16_t, Summon_NegateStep) & 0x8000;
    GAME_VAR(uint16_t, Summon_WasDefense) = GAME_VAR(uint16_t, Summon_WasDefense) & 0xff00;
    ax = (ax & 0xf01f) | 0x3;
    GAME_VAR(uint16_t, Summon_State) = ax;
}
