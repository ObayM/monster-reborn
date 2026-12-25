#include "../decomp.h"

/* periodic tick: every 128 counts of the low 7 bits of the flag word, call two helpers and bump the counter */
GAME_FN(0x407a20, CDECLCALL, void, Command_ShowBattleDamage, (void)) {
    uint32_t w = Event_Arg3;
    uint32_t b = GAME_VAR(uint32_t, 0xa57860);
    uint32_t a = GAME_VAR(uint32_t, 0xa57850);
    uint32_t lo = w & 0xff;
    uint32_t hi = w >> 8;
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        CALL(Battle_CalcResult, 0);
        CALL(AttackDisplay_ShowResult, a, b, lo, hi);
        uint32_t f = Command_State;
        f ^= ((f + 1) ^ f) & 0x7f;
        Command_State = f;
    }
    if (CALL(AttackDisplay_IsPlaying) == 0) {
        Command_State = Command_State & 0xffffbfffu;
    }
}
