#include "../decomp.h"

#if defined(CALL_CDECL64)
#define ANIM_CALL64_3(fn, a, b, c) ((uint64_t)CALL_CDECL64(fn, a, b, c))
#elif defined(CALL_CDECL_U64)
#define ANIM_CALL64_3(fn, a, b, c) ((uint64_t)CALL_CDECL_U64(fn, a, b, c))
#else
typedef uint64_t (*AnimCdecl64Fn)(uint32_t, uint32_t, uint32_t);
#define ANIM_CALL64_3(fn, a, b, c) (((AnimCdecl64Fn)(uintptr_t)(fn))(a, b, c))
#endif

/* per-frame update of a card flip/move animation: interpolates scale, angle, flip and position toward the target state */
GAME_FN(0x418b60, THISCALL, void, Anim_Update_418b60, (uint8_t *self)) {
    uint32_t g_a54e5c;
    int32_t p, div, scale, local4, idx, half;
    uint32_t u1, u2, mask, a, b, d;
    int32_t t;

    if (FIELD(uint8_t, self, 0x22) == 0) {
        uint32_t v = FIELD(uint16_t, self, 0x24);
        uint64_t r = ANIM_CALL64_3(0x45c140, v & 1, (v >> 1) & 0x1f, (v >> 6) & 0xff);
        FIELD(uint32_t, self, 0x38) = (uint32_t)r;
        FIELD(uint32_t, self, 0x3c) = (uint32_t)(r >> 32);
    }

    if (FIELD(int32_t, self, 0x14) == 0x100) {
        uint32_t ax, res;
        FIELD(uint32_t, self, 0x30) = FIELD(uint32_t, self, 0x38);
        ax = FIELD(uint16_t, self, 0x24);
        FIELD(uint32_t, self, 0x34) = FIELD(uint32_t, self, 0x3c);
        FIELD(uint16_t, self, 0x26) = (uint16_t)ax;
        if (FIELD(uint8_t, self, 0x21) != 0) {
            res = 0;
        } else {
            uint32_t dl = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1;
            uint32_t cx = (~ax) & 1;
            res = (((ax >> 14) & 1) + (dl ^ cx) * 2) << 7;
        }
        FIELD(uint32_t, self, 0x40) = res;
        t = FIELD(int32_t, self, 0x18);
        if (t <= 0 || t > 5) return;
        t = (int32_t)((uint32_t)FIELD(int32_t, self, 0x1c) - 16);
        FIELD(int32_t, self, 0x1c) = t;
        if (t != 0) return;
        FIELD(int32_t, self, 0x18) = 0;
        FIELD(int32_t, self, 0x1c) = 0;
        return;
    }

    p = (int32_t)((uint32_t)FIELD(int32_t, self, 0x14) + 0x20);
    FIELD(int32_t, self, 0x14) = p;
    {
        int32_t g0 = GAME_VAR(int32_t, 0x5f3000);
        int32_t g8 = GAME_VAR(int32_t, 0x5f3008);
        u1 = FIELD(uint16_t, self, 0x26);
        local4 = 0;
        div = (int32_t)((uint32_t)g0 - (uint32_t)(g0 >> 31)) >> 1;
        scale = (int32_t)((uint32_t)g8 << 16) / div;
    }

    if ((u1 & 0x3e) == 0x16) {
        if ((FIELD(uint8_t, self, 0x24) & 0x3e) != 0x16) {
            t = (int32_t)((uint32_t)(scale - 0x10000) * (uint32_t)p);
            t = (int32_t)((uint32_t)t + (uint32_t)((t >> 31) & 0xff)) >> 8;
            FIELD(int32_t, self, 0x44) = (int32_t)((uint32_t)t + 0x10000);
        } else {
            FIELD(uint32_t, self, 0x44) = 0x10000;
            local4 = 1;
        }
    } else if ((FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16) {
        t = (int32_t)((uint32_t)(0x10000 - scale) * (uint32_t)p);
        t = (int32_t)((uint32_t)t + (uint32_t)((t >> 31) & 0xff)) >> 8;
        FIELD(int32_t, self, 0x44) = (int32_t)((uint32_t)t + (uint32_t)scale);
    } else {
        FIELD(uint32_t, self, 0x44) = 0x10000;
        local4 = 1;
    }

    g_a54e5c = GAME_VAR(uint32_t, 0xa54e5c);
    mask = (~g_a54e5c) & 0xffff;
    u2 = FIELD(uint16_t, self, 0x24);
    b = (((u1 >> 14) & 1) + (((~u1) ^ mask) & 1) * 2) << 7;
    a = (((u2 >> 14) & 1) + (((~u2) ^ mask) & 1) * 2) << 7;
    if (FIELD(uint8_t, self, 0x21) != 0) {
        a = 0;
        b = 0;
    }
    d = a ^ b;
    half = (int32_t)((uint32_t)p - (uint32_t)(p >> 31)) >> 1;
    if (d == 0) {
        FIELD(uint32_t, self, 0x40) = a;
        local4++;
    } else if (d == 0x100) {
        FIELD(uint32_t, self, 0x40) = (b + (uint32_t)p) & 0x1ff;
    } else if (((a - b) & 0x1ff) > 0x100) {
        FIELD(uint32_t, self, 0x40) = (b - (uint32_t)half) & 0x1ff;
    } else {
        FIELD(uint32_t, self, 0x40) = ((uint32_t)half + b) & 0x1ff;
    }

    {
        uint32_t cur = FIELD(uint16_t, self, 0x24);
        if ((((u1 ^ cur) >> 8) & 0x80) == 0) {
            local4++;
            FIELD(uint32_t, self, 0x48) = (u2 >> 15) << 8;
        } else if ((cur & 0x8000) == 0) {
            FIELD(uint32_t, self, 0x48) = 0x100 - (uint32_t)p;
        } else {
            FIELD(int32_t, self, 0x48) = p;
        }
    }

    {
        int32_t s28 = FIELD(int32_t, self, 0x28);
        int32_t s38 = FIELD(int32_t, self, 0x38);
        if (s28 == s38 && FIELD(int32_t, self, 0x2c) == FIELD(int32_t, self, 0x3c)) {
            int32_t s3c = FIELD(int32_t, self, 0x3c);
            FIELD(int32_t, self, 0x30) = s38;
            local4++;
            FIELD(int32_t, self, 0x34) = s3c;
        } else {
            int32_t s3c = FIELD(int32_t, self, 0x3c);
            int32_t s2c, tv;
            idx = (int32_t)((((uint32_t)half) - 0x80) & 0x1ff);
            tv = ((int32_t *)0xa52ee8)[idx];
            FIELD(int32_t, self, 0x30) = (int32_t)((uint32_t)((int32_t)((uint32_t)(s38 - s28) * (uint32_t)tv) >> 16) + (uint32_t)s28);
            s2c = FIELD(int32_t, self, 0x2c);
            FIELD(int32_t, self, 0x34) = (int32_t)((uint32_t)((int32_t)((uint32_t)(s3c - s2c) * (uint32_t)tv) >> 16) + (uint32_t)s2c);
        }
    }

    if (local4 == 4) {
        FIELD(uint32_t, self, 0x14) = 0x100;
    }
}
