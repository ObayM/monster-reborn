#include "../decomp.h"

GAME_FN(0x5ad960, CDECLCALL, uint32_t, Summon_Flip, (uint32_t param_1, uint32_t param_2)) {
    uint32_t a1 = param_1 & 1;
    uint32_t old80 = GAME_VAR(uint32_t, Summon_Target);
    uint32_t d = (param_2 & 0xff) | 0x100;
    d = (d << 5) | (param_2 & 0x1f);
    d = (d << 1) | ((old80 & 0xf1ff4000u) ^ a1);
    GAME_VAR(uint16_t, Summon_How) = 2;
    GAME_VAR(uint32_t, Summon_Target) = d;

    uint32_t addr = Place_Card + param_2 * 0x90u + a1 * 0xd44u;
    uint32_t v = *(uint32_t *)addr;
    uint32_t old84 = GAME_VAR(uint32_t, Summon_Card);
    uint16_t w = *(uint16_t *)addr;
    GAME_VAR(uint32_t, Summon_Card) = (v & 0xfff) | (old84 & 0xffff0000u);

    uint16_t old8e = GAME_VAR(uint16_t, Summon_State);
    GAME_VAR(uint16_t, Summon_State) = (uint16_t)((old8e & 0xffef) | 0xc);
    if (CALL(Card_IsToon, (uint32_t)(w & 0xfff)) != 0)
        GAME_VAR(uint16_t, Summon_How) = 4;
    return CALL(Summon_Start);
}
