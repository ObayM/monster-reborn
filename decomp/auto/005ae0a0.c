#include "../decomp.h"

/* decides a 1 / 0 / -1 verdict from the two players' scores (param_1 = player index 0/1) */
GAME_FN(0x5ae0a0, CDECLCALL, int32_t, sub_5ae0a0, (uint32_t p1, int32_t p2, int32_t p3)) {
    int32_t opp = (int32_t)(1 - p1);
    int32_t a = (int32_t)CALL(sub_5ade40, opp, 0xffffffff);
    int32_t b = (int32_t)CALL(sub_5affd0, p1, p1, 0xffffffff, 1, 0);
    int32_t c = (int32_t)CALL(sub_5affd0, p1, p1, 0xffffffff, 0, 1);
    int32_t r = (int32_t)CALL(Field_CountMonsters, opp);
    if (r == 0) {
        int32_t v = (int32_t)CALL(sub_5b0330, p1, p1);
        uint32_t idx = (0xffffffffu - p1) & 1;
        uint32_t lim = GAME_VAR(uint16_t, Player_LifePoints + idx * 0xd44);
        if ((int32_t)lim <= v) {
            return p2 == 0 ? 1 : 0;
        }
    }
    if (p2 == 0) {
        return 1;
    }
    if (CALL(Field_CountActive, p1, 0x590) != 0) {
        return 0;
    }
    if (a - p2 >= 1000) {
        return 1;
    }
    if (p2 < p3) {
        int32_t m;
        if (p2 >= a && p2 >= 0x6a4) {
            return 0;
        }
        m = (b > c) ? b : c;
        if (p3 >= m && p3 > 0x5dc) {
            return 1;
        }
        if (CALL(Field_CountMonstersIf, opp, 1, 0) != 0 && p2 >= a) {
            return 0;
        }
    } else {
        if (p2 >= a) {
            return 0;
        }
        if (a - p2 <= 0x12c && GAME_VAR(uint16_t, Player_LifePoints + (p1 & 1) * 0xd44) > 0x12c) {
            return 0;
        }
    }
    return (p2 + 0x12c >= a) ? -1 : 1;
}
