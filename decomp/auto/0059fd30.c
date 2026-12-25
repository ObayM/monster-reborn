#include "../decomp.h"

GAME_FN(0x59fd30, THISCALL, void, Menu_DoFlipSummon, (void *self)) {
    uint32_t hi = ((uint32_t)Menu_Place >> 8) & 1;
    uint32_t lo = GAME_VAR(uint32_t, ADDR(Menu_Index)) & 0xff;
    CALL(Summon_Flip, hi, lo);
    Menu_State &= 0xfffd;
}
