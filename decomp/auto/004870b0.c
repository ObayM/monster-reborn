#include "../decomp.h"

/* updates scrolling/animation state and builds sprite entries for one object */
static int32_t sar32_4870b0(int32_t v, unsigned n) {
    if (v < 0) {
        return (int32_t)~((~(uint32_t)v) >> n);
    }
    return (int32_t)((uint32_t)v >> n);
}

static int32_t div_pow2_trunc_4870b0(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        u += (1u << n) - 1u;
    }
    return sar32_4870b0((int32_t)u, n);
}

static int32_t table_4870b0(uint32_t idx) {
    return *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + ((idx & 0x1ffu) << 2));
}

GAME_FN(0x4870b0, THISCALL, void, TributeMark_Draw, (uint8_t *self, uint32_t param2)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t t = *(int32_t *)(self + 0x14) - 0x80;

    if (t > 0) {
        int32_t c = sar32_4870b0(table_4870b0((uint32_t)(t - 0x80)), 8);
        *(int32_t *)(fr + 0x14) = c;
        if (c > 0xff) {
            *(int32_t *)(fr + 0x14) = 0xff;
            c = 0xff;
        }

        if (t < 0x80) {
            uint32_t obj;
            uint32_t vt;
            uint32_t idx;
            uint32_t subvt;
            uint32_t base50;
            uint32_t base88;
            uint32_t entry;
            uint32_t flags;

            *(int32_t *)(fr + 0x14) = 0;
            obj = *(uint32_t *)(self + 0x78);
            vt = *(uint32_t *)(uintptr_t)obj;
            CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj,
                      (void *)(fr + 0x14));

            idx = *(uint32_t *)(fr + 0x14);
            subvt = *(uint32_t *)(self + 0x28);
            CALL_THIS(*(uint32_t *)(uintptr_t)(subvt + 8),
                      (void *)(self + 0x28), idx, 0xffffffffu);

            base50 = *(uint32_t *)(self + 0x50);
            *(uint32_t *)(uintptr_t)(base50 + idx * 4u) = 0;

            flags = (uint32_t)*(uint16_t *)(self + 0x24);
            base88 = *(uint32_t *)(self + 0x88);
            entry = *(uint32_t *)(uintptr_t)(base88 + idx * 8u + 4u);

            CALL(Sprite_DrawBlendedRotated, param2, entry,
                       *(uint32_t *)(self + 0x1c),
                       *(uint32_t *)(self + 0x20),
                       ((flags & 0x4000u) >> 14) << 7,
                       0x10000u, 0x10000u, (uint32_t)c);
        } else {
            uint32_t flags = (uint32_t)*(uint16_t *)(self + 0x24);
            int32_t bit = (int32_t)((flags & 0x4000u) >> 14);
            int32_t angle = (bit - 3) * 0x80 + 3 * t;
            uint32_t obj;
            uint32_t vt;
            uint32_t idx1;
            uint32_t subvt;
            uint32_t base50;
            uint32_t base88;
            uint32_t entry1;
            int32_t adjusted;
            uint32_t f10;

            *(uint32_t *)(fr + 0x10) = (uint32_t)(0x180 - t) << 8;
            *(uint32_t *)(fr + 0x18) = 0;

            obj = *(uint32_t *)(self + 0x78);
            vt = *(uint32_t *)(uintptr_t)obj;
            CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj,
                      (void *)(fr + 0x18));

            idx1 = *(uint32_t *)(fr + 0x18);
            subvt = *(uint32_t *)(self + 0x28);
            CALL_THIS(*(uint32_t *)(uintptr_t)(subvt + 8),
                      (void *)(self + 0x28), idx1, 0xffffffffu);

            base50 = *(uint32_t *)(self + 0x50);
            *(uint32_t *)(uintptr_t)(base50 + idx1 * 4u) = 0;

            base88 = *(uint32_t *)(self + 0x88);
            entry1 = *(uint32_t *)(uintptr_t)(base88 + idx1 * 8u + 4u);
            adjusted = angle - div_pow2_trunc_4870b0(t - 0x80, 1);

            CALL(Sprite_DrawBlendedRotated, param2, entry1,
                       *(uint32_t *)(self + 0x1c),
                       *(uint32_t *)(self + 0x20),
                       (uint32_t)adjusted,
                       *(uint32_t *)(fr + 0x10),
                       *(uint32_t *)(fr + 0x10),
                       (uint32_t)div_pow2_trunc_4870b0(c, 1));

            obj = *(uint32_t *)(self + 0x78);
            vt = *(uint32_t *)(uintptr_t)obj;
            *(uint32_t *)(fr + 0x18) = 0;
            CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj,
                      (void *)(fr + 0x18));

            idx1 = *(uint32_t *)(fr + 0x18);
            subvt = *(uint32_t *)(self + 0x28);
            CALL_THIS(*(uint32_t *)(uintptr_t)(subvt + 8),
                      (void *)(self + 0x28), idx1, 0xffffffffu);

            f10 = *(uint32_t *)(fr + 0x10);
            base50 = *(uint32_t *)(self + 0x50);
            *(uint32_t *)(uintptr_t)(base50 + idx1 * 4u) = 0;

            base88 = *(uint32_t *)(self + 0x88);
            entry1 = *(uint32_t *)(uintptr_t)(base88 + idx1 * 8u + 4u);

            CALL(Sprite_DrawBlendedRotated, param2, entry1,
                       *(uint32_t *)(self + 0x1c),
                       *(uint32_t *)(self + 0x20),
                       (uint32_t)angle, f10, f10, (uint32_t)c);
        }
    }

    {
        uint32_t ebxVal;

        if (t < 0) {
            uint32_t orig = *(uint32_t *)(self + 0x14);
            int32_t tv = table_4870b0((uint32_t)t);
            int32_t term = sar32_4870b0((int32_t)((uint32_t)tv << 2), 16);

            *(uint32_t *)(fr + 0x10) = orig << 9;
            *(uint32_t *)(self + 0x18) += (uint32_t)term;
            ebxVal = (uint32_t)sar32_4870b0((int32_t)((uint32_t)tv << 7), 16);
        } else if (t == 0) {
            *(uint32_t *)(fr + 0x10) = 0x10000u;
            *(uint32_t *)(self + 0x18) += 4u;
            ebxVal = 0x80u;
        } else {
            int32_t half = div_pow2_trunc_4870b0(t, 1);
            int32_t term = sar32_4870b0(
                (int32_t)((uint32_t)table_4870b0((uint32_t)(half - 0x80)) << 2), 16);
            int32_t tv;

            *(uint32_t *)(self + 0x18) += (uint32_t)term + 4u;
            if (t < 0x80) {
                *(uint32_t *)(fr + 0x10) = 0x10000u;
            } else {
                *(uint32_t *)(fr + 0x10) = (uint32_t)t << 9;
            }

            tv = table_4870b0((uint32_t)half);
            ebxVal = (uint32_t)sar32_4870b0(
                (int32_t)((uint32_t)tv * 0xb0u), 16);
        }

        {
            uint32_t obj;
            uint32_t vt;
            uint32_t idx;
            uint32_t subvt;
            uint32_t base50;
            uint32_t f10;
            uint32_t f20;
            uint32_t f1c;
            uint32_t base88;
            uint32_t entry;
            uint32_t f18;

            *(uint32_t *)(fr + 0x18) = 1;
            obj = *(uint32_t *)(self + 0x78);
            vt = *(uint32_t *)(uintptr_t)obj;
            CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj,
                      (void *)(fr + 0x18));

            idx = *(uint32_t *)(fr + 0x18);
            subvt = *(uint32_t *)(self + 0x28);
            CALL_THIS(*(uint32_t *)(uintptr_t)(subvt + 8),
                      (void *)(self + 0x28), idx, 0xffffffffu);

            base50 = *(uint32_t *)(self + 0x50);
            f10 = *(uint32_t *)(fr + 0x10);
            *(uint32_t *)(uintptr_t)(base50 + idx * 4u) = 0;

            f20 = *(uint32_t *)(self + 0x20);
            f1c = *(uint32_t *)(self + 0x1c);
            base88 = *(uint32_t *)(self + 0x88);
            entry = *(uint32_t *)(uintptr_t)(base88 + idx * 8u + 4u);
            f18 = *(uint32_t *)(self + 0x18);

            CALL(Sprite_DrawBlendedRotated, param2, entry, f1c, f20,
                       0u - f18, f10, f10, ebxVal);
        }
    }

    if (t > 0) {
        uint32_t obj;
        uint32_t vt;
        uint32_t idx;
        uint32_t subvt;
        uint32_t base50;
        uint32_t base88;
        uint32_t entryObj;
        uint32_t vte;
        int32_t c2;
        uint8_t *entryPtr;
        uint32_t counter;

        obj = *(uint32_t *)(self + 0x78);
        vt = *(uint32_t *)(uintptr_t)obj;
        *(uint32_t *)(fr + 0x18) = 2;
        CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj,
                  (void *)(fr + 0x18));

        idx = *(uint32_t *)(fr + 0x18);
        subvt = *(uint32_t *)(self + 0x28);
        CALL_THIS(*(uint32_t *)(uintptr_t)(subvt + 8),
                  (void *)(self + 0x28), idx, 0xffffffffu);

        base50 = *(uint32_t *)(self + 0x50);
        *(uint32_t *)(uintptr_t)(base50 + idx * 4u) = 0;

        base88 = *(uint32_t *)(self + 0x88);
        entryObj = *(uint32_t *)(uintptr_t)(base88 + idx * 8u + 4u);
        vte = *(uint32_t *)(uintptr_t)entryObj;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vte + 0x38),
                  (void *)(uintptr_t)entryObj,
                  (void *)(fr + 0x24), (void *)(fr + 0x20));

        c2 = sar32_4870b0(table_4870b0((uint32_t)(t - 0x80)), 8);
        *(int32_t *)(fr + 0x14) = c2;
        if (c2 > 0xff) {
            *(int32_t *)(fr + 0x14) = 0xff;
        }

        entryPtr = self + 0xb4;
        *(int32_t *)(fr + 0x10) = t;
        *(uint32_t *)(fr + 0x1c) = 8;
        counter = 8;

        while (counter != 0) {
            int32_t q = div_pow2_trunc_4870b0(t, 3);

            if (t >= 0) {
                uint32_t obj2;
                uint32_t vt2;
                uint32_t idx2;
                uint32_t subvt2;
                uint32_t base502;
                uint32_t clampedNow;
                int32_t qq;
                int32_t qq16;
                int32_t ybase;
                int32_t out20;
                int32_t y;
                int32_t out24;
                int32_t xbase;
                int32_t x;
                uint32_t base882;
                uint32_t entryVal;
                uint32_t p2vt;

                *(uint32_t *)(fr + 0x18) = (uint32_t)((q & 1) + 2);

                obj2 = *(uint32_t *)(self + 0x78);
                vt2 = *(uint32_t *)(uintptr_t)obj2;
                CALL_THIS(*(uint32_t *)(uintptr_t)vt2,
                          (void *)(uintptr_t)obj2, (void *)(fr + 0x18));

                idx2 = *(uint32_t *)(fr + 0x18);
                subvt2 = *(uint32_t *)(self + 0x28);
                CALL_THIS(*(uint32_t *)(uintptr_t)(subvt2 + 8),
                          (void *)(self + 0x28), idx2, 0xffffffffu);

                base502 = *(uint32_t *)(self + 0x50);
                *(uint32_t *)(uintptr_t)(base502 + idx2 * 4u) = 0;

                clampedNow = *(uint32_t *)(fr + 0x14);
                qq = (int32_t)((uint32_t)q * (uint32_t)q);
                qq16 = div_pow2_trunc_4870b0(qq, 4);

                ybase = *(int32_t *)(entryPtr + 4);
                out20 = *(int32_t *)(fr + 0x20);
                y = ybase - qq16 - div_pow2_trunc_4870b0(out20, 1);

                out24 = *(int32_t *)(fr + 0x24);
                xbase = *(int32_t *)(entryPtr);
                x = xbase - div_pow2_trunc_4870b0(out24, 1);

                base882 = *(uint32_t *)(self + 0x88);
                entryVal = *(uint32_t *)(uintptr_t)(base882 + idx2 * 8u + 4u);
                p2vt = *(uint32_t *)(uintptr_t)param2;

                CALL_THIS(*(uint32_t *)(uintptr_t)(p2vt + 0xb0),
                          (void *)(uintptr_t)param2,
                          entryVal, (uint32_t)x, (uint32_t)y,
                          clampedNow, 0, 0, 0);
            }

            t = *(int32_t *)(fr + 0x10) - 0x10;
            entryPtr += 8;
            counter = *(uint32_t *)(fr + 0x1c) - 1u;
            *(int32_t *)(fr + 0x10) = t;
            *(uint32_t *)(fr + 0x1c) = counter;
        }
    }
}
