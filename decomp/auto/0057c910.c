#include "../decomp.h"

/* validates/advances a card word against the game's state/condition tables */
static void sub_57c910_advance_state(uint32_t old)
{
    uint32_t t = ((old & 0xff00u) + 0x100u) ^ (old & 0xffu);
    GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)t;
}

GAME_FN(0x57c910, CDECLCALL, uint32_t, sub_57c910, (uint16_t *param_1))
{
    uint32_t w2 = (uint32_t)param_1[1];
    if ((w2 & 0x3000u) != 0x2000u)
        return 1;

    uint32_t g = GAME_VAR(uint32_t, 0xa55c8c);
    uint32_t st = (g & 0xffffu) >> 8;

    if (st == 0) {
        uint32_t a = w2 & 1u;
        if (GAME_VAR(uint16_t, Player_LifePoints + a * 0xd44u) <= 0x1f4u)
            return 0;

        uint32_t found = 0;
        uint32_t cnt = (GAME_VAR(uint32_t, 0xa55c94) & 0x7f00u) >> 8;
        if (cnt != 0) {
            uint32_t i;
            for (i = 0; i < cnt; i++) {
                uint8_t b = GAME_VAR(uint8_t, 0xa55c96 + i);
                uint16_t w = param_1[1];
                w = (uint16_t)((w & 0xf03fu) | ((uint32_t)(b & 0x3fu) << 6));
                param_1[1] = w;
                uint8_t c = GAME_VAR(uint8_t, 0xa55c96 + i);
                if (c == 0x15 || c == 0x1c) {
                    uint32_t key = GAME_VAR(uint32_t, 0xa55ca8 + i * 4u) & 0xffu;
                    uint32_t mv = CALL(Card_GetMappedValue, key);
                    if (mv == (uint32_t)param_1[0])
                        found = 1;
                }
                cnt = (GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7fu;
            }
        }

        if (found) {
            uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
            uint32_t bit = (uint32_t)param_1[1] & 1u;
            if ((v >> bit) & 1u) {
                GAME_VAR(uint16_t, 0xa558b4) = 1;
            } else {
                char buf[256] = {0};
                uint32_t r = CALL(Card_Name, (uint32_t)param_1[0]);
                CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x18u, r);
                CALL(sub_5bf800, (uint32_t)(uintptr_t)buf);
                CALL(SetGlobalPair_5bf9a0, 1u, 0u);
            }
            sub_57c910_advance_state(GAME_VAR(uint32_t, 0xa55c8c));
            return 0;
        }

        uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        uint32_t bit = (uint32_t)param_1[1] & 1u;
        if (((v >> bit) & 1u) == 0)
            CALL(sub_5bf800, 0x107u);
        return 0xffffffffu;
    }

    if (st == 1) {
        if (GAME_VAR(uint16_t, 0xa558b4) == 0)
            return 0xffffffffu;
        sub_57c910_advance_state(g);
        return 0;
    }

    if (st == 2) {
        CALL(sub_578460, w2 & 1u, 500u);
        sub_57c910_advance_state(GAME_VAR(uint32_t, 0xa55c8c));
        return 0;
    }

    return 1;
}
