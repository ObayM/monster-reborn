#include "../decomp.h"

/* validates a 6-byte record with type tag 0x540 and runs a two-stage challenge/response against a global state counter */
GAME_FN(0x57dc40, CDECLCALL, uint32_t, sub_57dc40, (uint16_t *p))
{
    uint16_t v = *(uint16_t *)((uint8_t *)p + 2);
    uint32_t st;

    if ((v & 0xfc0) != 0x540)
        return 1;

    st = (uint32_t)(GAME_VAR(uint16_t, 0xa55c8c) >> 8);
    if (st == 0) {
        uint32_t idx = v & 1;
        uint16_t *tbl = &GAME_VAR(uint16_t, Player_LifePoints);

        if (tbl[idx * 1698u] <= 1000u)
            return 0xffffffffu;

        if ((((GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3) >> (v & 1)) & 1) {
            GAME_VAR(uint16_t, 0xa558b4) = 1;
        } else {
            uint8_t buf[256];
            uint32_t arg = *(uint16_t *)p;
            uint32_t r = CALL(Card_Name, arg);
            CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x48, r);
            CALL(sub_5bf800, (uint32_t)(uintptr_t)buf);
            CALL(SetGlobalPair_5bf9a0, 1, 0);
        }
    } else if (st == 1) {
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            uint16_t v2;
            uint8_t d, c;
            uint32_t arg3;

            CALL(sub_578460, v & 1, 1000);
            v2 = *(uint16_t *)((uint8_t *)p + 2);
            d = GAME_VAR(uint8_t, 0xa577fa);
            c = (uint8_t)(((uint8_t)~((uint8_t)v2) ^ d) & 1);
            c = (uint8_t)(c + 1);
            c = (uint8_t)(c << 4);
            c = (uint8_t)((c & 0xf3) | 3);
            arg3 = (((uint32_t)(*(uint16_t *)((uint8_t *)p + 4) >> 5) & 0xff) << 8) | (uint32_t)c;
            CALL(Dispatch_579790, (uint32_t)(v2 & 1), (uint32_t)*(uint16_t *)p, arg3);
        }
    } else {
        return 0xffffffffu;
    }

    GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8c) + 0x100);
    return 0;
}
