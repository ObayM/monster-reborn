#include "../decomp.h"

static int32_t div256_trunc(int32_t v) {
    return v / 256;
}

/* computes a scaled fixed position from packed params, fires virtual calls and spawns an effect */
GAME_FN(0x456740, THISCALL, uint32_t, sub_456740, (uint8_t *self, uint32_t arg)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    volatile uint32_t *slot10 = (volatile uint32_t *)(fr + 0x10);
    volatile uint32_t *slot14 = (volatile uint32_t *)(fr + 0x14);
    volatile uint32_t *slot1c = (volatile uint32_t *)(fr + 0x1c);

    uint32_t w = *(uint16_t *)(self + 0x1a);
    uint64_t r1 = CALL64(Place_GetScreenPos, w & 1u, (w >> 1) & 0x1fu, (w >> 6) & 0xffu);
    uint32_t lo1 = (uint32_t)r1;
    *slot1c = (uint32_t)(r1 >> 32);

    w = *(uint16_t *)(self + 0x18);
    uint64_t r2 = CALL64(Place_GetScreenPos, w & 1u, (w >> 1) & 0x1fu, (w >> 6) & 0xffu);
    uint32_t lo2 = (uint32_t)r2;
    uint32_t hi2 = (uint32_t)(r2 >> 32);

    int32_t bp = *(int32_t *)(self + 0x10);
    uint32_t t = (uint32_t)bp - 0x80u;
    *slot10 = t;

    uint32_t ti = (bp >= 0x80) ? (t * 2u) : t;
    ti &= 0x1ffu;
    int32_t tab = ((const int32_t *)0xa52ee8)[ti];
    *slot14 = (uint32_t)(div256_trunc(tab) + 0x100);

    int32_t scale = 0;
    if (bp >= 0x80) {
        scale = (int32_t)(*slot10 * 4u);
    }

    int32_t q1 = div256_trunc((int32_t)((lo1 - lo2) * (uint32_t)scale));
    int32_t q2 = div256_trunc((int32_t)((*slot1c - hi2) * (uint32_t)scale));
    uint32_t x = (uint32_t)q1 + lo2;
    uint32_t y = (uint32_t)q2 + hi2;

    uint32_t v14 = *(uint32_t *)(self + 0x14);
    uint8_t *gs = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);

    uint32_t obj = FIELD(uint32_t, gs, 0x50);
    uint32_t vt1 = *(uint32_t *)obj;
    *slot10 = v14;

    CALL_THIS(*(uint32_t *)vt1, (uint8_t *)obj, (uint32_t)(fr + 0x10));

    uint32_t v10 = *slot10;
    uint32_t vtg = *(uint32_t *)gs;
    CALL_THIS(*(uint32_t *)(vtg + 8), gs, v10, 0xffffffffu);

    uint32_t iStackC = *slot14;
    uint32_t arr = FIELD(uint32_t, gs, 0x28);
    uint32_t idx1 = *slot10;
    *(uint32_t *)(arr + idx1 * 4u) = 0;

    uint32_t w18 = *(uint16_t *)(self + 0x18);
    uint32_t bglob = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t angle = (((~bglob) & 1u) ^ ((~w18) & 1u)) << 8;
    uint32_t arr60 = FIELD(uint32_t, gs, 0x60);
    uint32_t idx2 = *slot10;
    uint32_t a2 = *(uint32_t *)(arr60 + idx2 * 8u + 4u);

    CALL(sub_422c00, arg, a2, x, y, angle, iStackC << 6, iStackC << 6, 0x80u);

    uint32_t cur = *(uint32_t *)(self + 0x10);
    if (cur == 0xc0u) {
        uint32_t r = CALL(Sound_Play, 0x1000000au, 0);
        *(uint8_t *)(self + 4) = 0;
        return r;
    }
    return cur;
}
