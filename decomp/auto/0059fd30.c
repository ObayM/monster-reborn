#include "../decomp.h"

GAME_FN(0x59fd30, THISCALL, void, Menu_DoFlipSummon, (void *self)) {
    uint32_t hi = ((uint32_t)GAME_VAR(uint16_t, Menu_Place) >> 8) & 1;
    uint32_t lo = GAME_VAR(uint32_t, Menu_Index) & 0xff;
    CALL(Summon_Flip, hi, lo);
    GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
}
