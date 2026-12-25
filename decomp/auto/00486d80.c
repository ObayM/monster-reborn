#include "../decomp.h"

static void Call45c140(uint32_t a, uint32_t b, uint32_t c, uint32_t *lo, uint32_t *hi) {
    uint64_t r = CALL64(Place_GetScreenPos, a, b, c);
    *lo = (uint32_t)r;
    *hi = (uint32_t)(r >> 32);
}

/* constructs an effect object, initialising its sub-objects and random offsets */
GAME_FN(0x486d80, THISCALL, uint32_t, TributeMark_Construct, (uint8_t *self, uint16_t *param1, uint32_t param2)) {
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t block[4];
    uint32_t alloc2_buf;
    uint8_t *edi;

    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, self, 0x00) = ADDR(PlaceMark_BaseVtable);
    FIELD(uint8_t, self, 0x10) = (uint8_t)param2;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;

    edi = self + 0x28;

    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    CALL(Vector_ConstructWithAlloc, edi + 0x7c, (uint8_t *)&param2);

    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(TributeMark_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x110;

    {
        uint16_t v = *(uint16_t *)param1;
        uint32_t lo, hi;
        Call45c140((uint32_t)(v & 1), (uint32_t)((v >> 1) & 0x1f), (uint32_t)((v >> 6) & 0xff), &lo, &hi);
        FIELD(uint32_t, self, 0x1c) = lo;
        FIELD(uint32_t, self, 0x20) = hi;
    }

    FIELD(uint16_t, self, 0x24) = *(uint16_t *)param1;

    {
        uint32_t s1 = CALL(String_Construct, (uint8_t *)str1, (const char *)STR(0x5ec7a0, "duel/effect/sacrifice.txt"), (uint8_t *)&param1);
        uint32_t s2;

        ((uint8_t *)&alloc2_buf)[0] = ORIG_STACK(uint8_t, 0x13);
        ((uint8_t *)&alloc2_buf)[1] = ORIG_STACK(uint8_t, 0x14);
        ((uint8_t *)&alloc2_buf)[2] = ORIG_STACK(uint8_t, 0x15);
        ((uint8_t *)&alloc2_buf)[3] = ORIG_STACK(uint8_t, 0x16);

        s2 = CALL(String_Construct, (uint8_t *)str2, (const char *)STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&alloc2_buf);

        CALL(String_Concat, (uint8_t *)block, s2, s1);

        {
            uint32_t vtbl = FIELD(uint32_t, edi, 0x00);
            uint32_t fn = *(uint32_t *)vtbl;
            CALL_THIS(fn, edi, block[0], block[1], block[2], block[3]);
        }
    }

    CALL(String_Tidy, (uint8_t *)str2, 1);
    CALL(String_Tidy, (uint8_t *)str1, 1);

    {
        int32_t counter = 0;
        uint32_t offset = 0xb4;
        do {
            uint32_t r = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister));
            uint32_t scale = (r & 0x1f) + 0x10;
            int32_t tmp = counter;
            int32_t sign = tmp >> 31;
            int32_t idx_base;
            uint32_t idx1, idx2;
            int32_t t1, t2;
            uint32_t prod1, prod2;
            int32_t shift1, shift2;
            uint32_t base1, base2;

            sign &= 7;
            idx_base = (tmp + sign) >> 3;
            idx1 = (uint32_t)idx_base & 0x1ff;
            idx2 = (uint32_t)(idx_base - 0x80) & 0x1ff;

            t1 = GAME_VAR(int32_t, ADDR(Math_Cosines) + idx1 * 4);
            prod1 = (uint32_t)t1 * scale;
            shift1 = (int32_t)prod1 >> 16;
            base1 = FIELD(uint32_t, self, 0x1c);
            FIELD(uint32_t, self, offset) = (uint32_t)shift1 + base1;

            t2 = GAME_VAR(int32_t, ADDR(Math_Cosines) + idx2 * 4);
            prod2 = (uint32_t)t2 * scale;
            shift2 = (int32_t)prod2 >> 16;
            base2 = FIELD(uint32_t, self, 0x20);
            FIELD(uint32_t, self, offset + 4) = (uint32_t)shift2 + base2;

            counter += 0x200;
            offset += 8;
        } while (counter < 0x1000);
    }

    return (uint32_t)self;
}
