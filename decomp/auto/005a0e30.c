#include "../decomp.h"

GAME_FN(0x5a0e30, CDECLCALL, void, Battle_RememberTargets, (void)) {
    uint32_t cnt = 0;
    int32_t i = 0;
    do {
        uint32_t v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
        uint32_t r = CALL(Monster_CanFight, v & 1, (v >> 8) & 7, (v >> 1) & 1, (uint32_t)i);
        if (r != 0) cnt++;
        i++;
    } while (i <= 4);

    uint32_t r2 = CALL(Field_CountMonsters, (GAME_VAR(uint32_t, Battle_State) >> 1) & 1);
    GAME_VAR(uint16_t, Battle_TargetCount) = (uint16_t)(((cnt & 0xff) << 8) | (r2 & 0xff));

    i = 0;
    do {
        uint32_t v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
        uint32_t a, b;
        if (i == 0) {
            a = v & 1;
            b = v >> 8;
        } else {
            a = (v >> 1) & 1;
            b = v >> 0xb;
        }
        a &= 1;
        b &= 7;
        uint32_t e = GAME_VAR(uint32_t, Place_Card + (b * 0x24 + a * 0x351) * 4);
        uint32_t res = ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2;
        i++;
        GAME_VAR(uint16_t, Battle_TargetCount + i * 2) = (uint16_t)res;
    } while (i < 2);
}
