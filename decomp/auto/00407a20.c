#include "../decomp.h"

/* periodic tick: every 128 counts of the low 7 bits of the flag word, call two helpers and bump the counter */
GAME_FN(0x407a20, CDECLCALL, void, sub_407a20, (void)) {
    uint32_t w = GAME_VAR(uint16_t, Event_Arg3);
    uint32_t b = GAME_VAR(uint32_t, 0xa57860);
    uint32_t a = GAME_VAR(uint32_t, 0xa57850);
    uint32_t lo = w & 0xff;
    uint32_t hi = w >> 8;
    if ((GAME_VAR(uint8_t, Command_State) & 0x7f) == 0) {
        CALL(Battle_CalcResult, 0);
        CALL(sub_413ba0, a, b, lo, hi);
        uint32_t f = GAME_VAR(uint32_t, Command_State);
        f ^= ((f + 1) ^ f) & 0x7f;
        GAME_VAR(uint32_t, Command_State) = f;
    }
    if (CALL(sub_413b80) == 0) {
        GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
    }
}
