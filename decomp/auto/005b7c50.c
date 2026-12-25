#include "../decomp.h"

static int32_t Repeat5be050_5b7c50(int32_t v, int32_t n) {
    if (n > 0) {
        do {
            v = (int32_t)CALL(Half_RoundUp, v);
            n--;
        } while (n != 0);
    }
    return v;
}

GAME_FN(0x5b7c50, CDECLCALL, void, Battle_CalcStats, (uint32_t param)) {
    int32_t b[6];
    uint32_t p0, p1, i;
    uint32_t eaddr1;
    uint32_t ret;

    p1 = ((GAME_VAR(uint32_t, Battle_State) & 0xffff) >> 1) & 1;
    p0 = GAME_VAR(uint32_t, Battle_State) & 1;
    eaddr1 = 0xa57854 - 16 * p0;

    for (i = 0; (int32_t)(0xa57848 + 16 * i) < 0xa57868; i++) {
        uint32_t st = GAME_VAR(uint32_t, Battle_State);
        uint32_t side, idx, d, v, e, dx;
        uint8_t *A;
        if (i == p0) {
            side = (st & 0xffff) & 1;
            idx = ((st & 0xffff) >> 8) & 7;
        } else {
            side = ((st & 0xffff) >> 1) & 1;
            idx = ((st & 0xffff) >> 11) & 7;
        }
        A = (uint8_t *)(Place_Card + side * 0xd44 + idx * 0x90);
        d = *(uint32_t *)A;
        v = ((((uint32_t)A[6] & 1) << 4 | idx) << 1) | side;
        v ^= (((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2) << 8;
        e = 0xa57848 + 16 * i;
        *(uint16_t *)(e - 4) = (uint16_t)v;
        dx = *(uint16_t *)A;
        *(uint32_t *)(e) = 0;
        *(uint32_t *)(e + 4) = 0;
        *(uint32_t *)(e + 8) = 0;
        *(uint16_t *)(e - 2) = (uint16_t)(dx & 0xfff);
        CALL(Monster_CalcStats, side, idx, (uint32_t)(uintptr_t)&b[3 * i]);
    }

    if (GAME_VAR(uint32_t, Battle_State) & 4) {
        *(uint16_t *)(eaddr1 + 2) = 0;
        *(uint32_t *)(eaddr1 + 4) = 0;
        *(uint32_t *)(eaddr1 + 8) = 0;
        if (GAME_VAR(uint32_t, Battle_State) & 4) goto done;
    }

    ret = CALL(Card_IsProhibited, *(uint16_t *)(0xa57846 + 16 * p0),
                     (uint32_t)(*(uint16_t *)(Battle_Fighters + 16 * p0)) >> 8);
    if (ret == 0) {
        int32_t n = (int32_t)CALL(Place_CountAffecting, p0, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x44b);
        uint32_t id = CALL(Card_Kind, *(uint16_t *)(0xa57846 + 16 * p0)) & 0xffff;
        if (id == 0x1dd) {
            uint16_t r = (uint16_t)CALL(Monster_Attribute, p1, (GAME_VAR(uint32_t, Battle_State) >> 11) & 7);
            if (r == 6) {
                int32_t v = 1000;
                if (GAME_VAR(uint32_t, Duel_Flags) & 0x100000) v = -1000;
                v = Repeat5be050_5b7c50(v, n);
                b[p0 * 3 + 1] += v;
                if (param != 0) {
                    uint32_t a = (param & 0xffff0000u) | *(uint16_t *)(0xa57846 + 16 * p0);
                    CALL(Event_ShowEffect, p0, a, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
                }
            }
        } else if (id == 0x4e5) {
            uint16_t r = (uint16_t)CALL(Monster_Race, p1, (GAME_VAR(uint32_t, Battle_State) >> 11) & 7);
            if (r == 0xf) {
                int32_t v = 2000;
                if (GAME_VAR(uint32_t, Duel_Flags) & 0x100000) v = -2000;
                v = Repeat5be050_5b7c50(v, n);
                b[p0 * 3 + 1] += v;
                b[p0 * 3 + 2] += v;
                if (param != 0) {
                    uint32_t a = ((uint32_t)(uintptr_t)&b[p0 * 3 + 2] & 0xffff0000u) |
                                 *(uint16_t *)(0xa57846 + 16 * p0);
                    CALL(Event_ShowEffect, p0, a, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
                }
            }
        }
    }

    ret = CALL(Card_IsProhibited, *(uint16_t *)(eaddr1 + 2), (uint32_t)(*(uint16_t *)(eaddr1)) >> 8);
    if (ret == 0) {
        int32_t n = (int32_t)CALL(Place_CountAffecting, p1, (GAME_VAR(uint32_t, Battle_State) >> 11) & 7, 0x44b);
        uint32_t id = CALL(Card_Kind, *(uint16_t *)(eaddr1 + 2)) & 0xffff;
        if (id == 0x11f) {
            uint16_t r = (uint16_t)CALL(Monster_Attribute, p0, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
            if (r == 1) {
                b[p1 * 3 + 2] = (int32_t)CALL(Half_RoundUp, b[p1 * 3 + 2]);
                if (param != 0) {
                    uint32_t a = (param & 0xffff0000u) | *(uint16_t *)(eaddr1 + 2);
                    CALL(Event_ShowEffect, p1, a, (GAME_VAR(uint32_t, Battle_State) >> 11) & 7);
                }
            }
        } else if (id == 0x4e5) {
            uint16_t r = (uint16_t)CALL(Monster_Race, p0, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
            if (r == 0xf) {
                int32_t v = 2000;
                if (GAME_VAR(uint32_t, Duel_Flags) & 0x100000) v = -2000;
                v = Repeat5be050_5b7c50(v, n);
                b[p1 * 3 + 1] += v;
                b[p1 * 3 + 2] += v;
                if (param != 0) {
                    uint32_t a = ((uint32_t)(uintptr_t)&b[p1 * 3 + 2] & 0xffff0000u) |
                                 *(uint16_t *)(eaddr1 + 2);
                    CALL(Event_ShowEffect, p1, a, (GAME_VAR(uint32_t, Battle_State) >> 11) & 7);
                }
            }
        }
    }

    {
        int32_t n = (int32_t)CALL(Place_CountAffecting, p0, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x44b);
        int32_t m = (int32_t)CALL(Place_CountAttached, p0, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x291);
        int32_t t = (int32_t)CALL(Half_RoundUp, b[p1 * 3 + 1]);
        int32_t v = m * t;
        v = Repeat5be050_5b7c50(v, n);
        b[p0 * 3 + 1] += v;
    }

    if (param != 0) {
        uint32_t side = p0 & 1;
        uint32_t idx = (GAME_VAR(uint32_t, Battle_State) >> 8) & 7;
        uint32_t soff = side * 0xd44;
        if (*(uint16_t *)(Place_LinkCount + idx * 0x90 + soff) != 0) {
            uint32_t esi_base = side * 0x6a2;
            int32_t j = 0;
            *(uint32_t *)((uint8_t *)guest_frame() + 0x48) = esi_base;
            do {
                uint32_t k = esi_base + idx * 0x48 + (uint32_t)j;
                uint16_t w = *(uint16_t *)(Place_LinkFrom + 2 * k);
                uint8_t fl = *(uint8_t *)(Place_LinkKind + 2 * k);
                uint32_t lo = w & 0xff;
                uint32_t hi = (w >> 8) & 0xff;
                if ((fl & 0xf) == 1) {
                    if (CALL(Place_HasActive, lo, hi, 0x291) != 0) {
                        uint32_t x = *(uint16_t *)(Place_Card + hi * 0x90 + (lo & 1) * 0xd44) & 0xfff;
                        CALL(Event_ShowEffect, lo, x, hi);
                    }
                }
                idx = (GAME_VAR(uint32_t, Battle_State) >> 8) & 7;
                j++;
            } while (j < (int32_t)*(uint16_t *)(Place_LinkCount + idx * 0x90 + soff));
        }
    }

done:
    for (i = 0; (int32_t)(0xa5784c + 16 * i) < 0xa5786c; i++) {
        int32_t x0 = b[3 * i + 1];
        int32_t x1 = b[3 * i + 2];
        *(uint32_t *)(0xa57848 + 16 * i) = (uint32_t)(((x0 < 0) ? 0 : -1) & x0);
        *(uint32_t *)(0xa5784c + 16 * i) = (uint32_t)(((x1 < 0) ? 0 : -1) & x1);
    }
}
