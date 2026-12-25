#include "../decomp.h"

/* constructor for the deck-edit screen object: initialises sub-objects, loads background and font, sets up 8 child widgets and a 10-entry vector */
GAME_FN(0x463420, THISCALL, uint8_t *, DeckScreen_Ctor, (uint8_t *self)) {
    uint8_t *gframe = (uint8_t *)guest_frame();
    uint8_t *alloc12 = gframe + 0x12;
    uint8_t *alloc13 = gframe + 0x13;
    uint8_t *str1 = gframe + 0x3c;
    uint8_t *str2 = gframe + 0x2c;
    uint32_t stk[5] = {0, 0, 0, 0, 0};
    uint8_t *edi;
    uint32_t r1, r2;
    int k;

    CALL(Array_ForEachStride, self + 0x20, 0x10, 4, 0x44c710, AT_Vector_DestroyAll);
    FIELD(uint32_t, self, 0x60) = STR(0x5db7f8, "p}G");
    FIELD(uint32_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x6c) = 0;
    FIELD(uint32_t, self, 0x68) = 0;

    CALL(Array_ForEachStride, self + 0x70, 0x10, 4, 0x44c710, AT_Vector_DestroyAll);
    CALL(Array_ForEachStride, self + 0xb0, 0x10, 4, 0x44c710, AT_Vector_DestroyAll);

    edi = self + 0x114;
    FIELD(uint32_t, self, 0x110) = 0;
    CALL(sub_417f80, edi);
    CALL(sub_44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    CALL(sub_486050, edi + 0x7c, alloc12);
    FIELD(uint32_t, edi, 0) = 0x5da45c;

    FIELD(uint32_t, self, 0x1a0) = 0xffffffff;
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1bc) = 0;
    FIELD(uint8_t, self, 0x209) = 0;
    CALL(Array_ForEachStride, self + 0x20c, 0xd8, 8, 0x4638e0, AT_Obj_Destroy_463a40);

    FIELD(uint32_t, self, 0x8f0) = 0xffffffff;
    CALL(Array_ForEachStride, self + 0x8f4, 0x1c, 4, AT_InitVector_463d30, AT_Holder_ReleaseData);
    CALL(sub_462c70, self + 0x964);

    FIELD(uint32_t, self, 0xa4c) = 0;
    FIELD(uint32_t, self, 0xa48) = 0x5db058;
    FIELD(uint32_t, self, 0xa54) = 0;
    FIELD(uint32_t, self, 0xa50) = 0;
    FIELD(uint32_t, self, 0xa5c) = 0;
    FIELD(uint32_t, self, 0xa58) = 0x5db7f0;
    FIELD(uint32_t, self, 0xa64) = 0;
    FIELD(uint32_t, self, 0xa60) = 0;
    FIELD(uint32_t, self, 0xa6c) = 0;
    FIELD(uint8_t, self, 0xa68) = *alloc12;
    FIELD(uint32_t, self, 0xa70) = 0;
    FIELD(uint32_t, self, 0xa74) = 0;
    CALL(sub_46a8e0, self + 0xa78);

    FIELD(uint32_t, self, 0xbe4) = 0;
    FIELD(uint8_t, self, 0xbe0) = *alloc12;
    FIELD(uint32_t, self, 0xbe8) = 0;
    FIELD(uint32_t, self, 0xbec) = 0;
    FIELD(uint8_t, self, 0xbf0) = 0;
    FIELD(uint32_t, self, 0) = 0x5db7ec;
    GAME_VAR(uint32_t, 0x5f3390) = (uint32_t)self;
    GAME_VAR(uint32_t, 0x5f33a0) = 0;
    FIELD(uint32_t, self, 0xbf4) = 0;
    FIELD(uint8_t, self, 0x208) = 0;
    FIELD(uint32_t, self, 0x204) = 0xffffffff;
    FIELD(uint32_t, self, 0x200) = 0xffffffff;

    for (k = 0; k < 4; k++) {
        FIELD(uint32_t, self, 0x1c0 + 16 * k) = 0;
        FIELD(uint32_t, self, 0x1c4 + 16 * k) = 0;
        FIELD(uint32_t, self, 0x1c8 + 16 * k) = 0;
        FIELD(uint32_t, self, 0x1cc + 16 * k) = 0;
        FIELD(uint32_t, self, 0xf0 + 4 * k) = 0xffffffff;
        FIELD(uint32_t, self, 0x100 + 4 * k) = 0;
    }

    r1 = CALL(String_Construct, str1, STR(0x5ec3d8, "deck_c/kabegami.txt"), alloc12);
    r2 = CALL(String_Construct, str2, STR(0x5eb5e0, "Mege/y/"), alloc13);
    CALL(StrCopyAppend_40eed0, (uint32_t)&stk[1], r2, r1);
    CALL_THIS(*(uint32_t *)FIELD(uint32_t, edi, 0), edi, stk[1], stk[2], stk[3], stk[4]);
    CALL(RefString_Release, str2, 1);
    CALL(RefString_Release, str1, 1);

    stk[3] = 0x4636d1;
    stk[4] = 1;

    for (k = 0; k < 8; k++) FIELD(uint32_t, self, 0x8cc + 4 * k) = 0;

    {
        uint32_t *tbl = (uint32_t *)0x5db6e0;
        uint32_t *slot = (uint32_t *)(self + 0x8cc);
        uint8_t *elem = self + 0x20c;

        do {
            uint32_t len, i, val, a, b;
            const uint8_t *src = (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt");

            ((uint8_t *)&stk[1])[0] = *alloc13;
            CALL(RefString_Release, &stk[1], 0);

            len = 0;
            while (src[len] != 0) len++;

            if ((CALL(StrBuf_Reserve, &stk[1], len, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)stk[2];
                for (i = 0; i < len; i++) dst[i] = src[i];
                stk[3] = len;
                ((uint8_t *)stk[2])[len] = 0;
            }

            CALL(sub_463ac0, elem, stk[1], stk[2], stk[3], stk[4]);

            a = tbl[0];
            b = tbl[1];
            FIELD(uint32_t, elem, 0xa0) = a;
            FIELD(uint32_t, elem, 0xa4) = b;
            CALL(sub_46ff50, elem, 0, 9);

            val = slot[0];
            stk[4] = val;
            CALL(String_Construct, &stk[0], STR(0x5ec3c0, "%02d"), alloc13);
            CALL(sub_46fc10, elem, stk[0], stk[1], stk[2], stk[3], stk[4]);

            tbl += 2;
            slot += 1;
            elem += 0xd8;
        } while ((int32_t)(uint32_t)tbl < 0x5db720);
    }

    {
        uint8_t *objp = gframe + 0x2c;
        uint32_t next, obj, vtable, fn;

        FIELD(uint32_t, objp, 4) = 0;
        FIELD(uint32_t, objp, 0) = STR(0x5db7e4, "0}G");
        FIELD(uint32_t, objp, 0xc) = 0;
        FIELD(uint32_t, objp, 8) = 0;

        {
            uint8_t *vec = self + 0xa68;
            uint32_t begin = FIELD(uint32_t, vec, 4);
            uint32_t cnt = 0;
            int insert = 0;

            if (begin == 0) {
                cnt = 0;
                insert = 1;
            } else {
                uint32_t end = FIELD(uint32_t, vec, 8);
                uint32_t sz = (uint32_t)((int32_t)(end - begin) >> 4);
                if (sz < 10) {
                    cnt = sz;
                    insert = 1;
                } else if (sz > 10) {
                    uint32_t r = CALL(NodeRange_Copy, end, end, begin + 0xa0);
                    uint32_t oldend = FIELD(uint32_t, vec, 8);
                    CALL(Array_DestroyRange, r, oldend);
                    FIELD(uint32_t, vec, 8) = r;
                }
            }

            if (insert) {
                CALL(Vec16_InsertFill, vec, FIELD(uint32_t, vec, 8), 10 - cnt, (uint32_t)objp);
            }
        }

        next = FIELD(uint32_t, objp, 8);
        FIELD(uint32_t, objp, 0) = STR(0x5db7e4, "0}G");
        if (next != 0) {
            if (next == (uint32_t)objp) {
                obj = FIELD(uint32_t, objp, 4);
                if (obj != 0) {
                    vtable = ((uint32_t *)obj)[0];
                    fn = ((uint32_t *)vtable)[0];
                    CALL_THIS(fn, (void *)obj, 1);
                }
            } else {
                FIELD(uint32_t, (void *)next, 0xc) = FIELD(uint32_t, objp, 0xc);
                FIELD(uint32_t, (void *)FIELD(uint32_t, objp, 0xc), 8) = next;
            }
        }
    }

    FIELD(uint32_t, self, 0xbd8) = 0;
    FIELD(uint32_t, self, 0xbd4) = 0;
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x4) = 0;
    FIELD(uint32_t, self, 0x1b8) = 0;
    return self;
}
