#include "../decomp.h"

/* the other computer started it */
GAME_FN(0x5ad710, CDECLCALL, void, Summon_StartReceived, (void)) {
    uint16_t ax = Summon_State;
    GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) = GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) & 0x8000;
    Summon_WasDefense = Summon_WasDefense & 0xff00;
    ax = (ax & 0xf01f) | 0x3;
    Summon_State = ax;
}
