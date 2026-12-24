#include "../decomp.h"

/* constructor for the deck-edit screen object: initialises sub-objects, loads background and font, sets up 8 child widgets and a 10-entry vector */
GAME_FN(0x463420, THISCALL, uint8_t *, DeckScreen_Ctor_463420, (uint8_t *self)) {
    uint8_t *gframe = (uint8_t *)guest_frame();
    uint8_t *alloc12 = gframe + 0x12;
    uint8_t *alloc13 = gframe + 0x13;
    uint8_t *str1 = gframe + 0x3c;
    uint8_t *str2 = gframe + 0x2c;
    uint32_t stk[5] = {0, 0, 0, 0, 0};
    uint8_t *edi;
    uint32_t r1, r2;
    int k;

    CALL_STD(0x5c3e67, self + 0x20, 0x10, 4, 0x44c710, 0x43ffd0);
    FIELD(uint32_t, self, 0x60) = 0x5db7f8;
    FIELD(uint32_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x6c) = 0;
    FIELD(uint32_t, self, 0x68) = 0;

    CALL_STD(0x5c3e67, self + 0x70, 0x10, 4, 0x44c710, 0x43ffd0);
    CALL_STD(0x5c3e67, self + 0xb0, 0x10, 4, 0x44c710, 0x43ffd0);

    edi = self + 0x114;
    FIELD(uint32_t, self, 0x110) = 0;
    CALL_THIS(0x417f80, edi);
    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    CALL_THIS(0x486050, edi + 0x7c, alloc12);
    FIELD(uint32_t, edi, 0) = 0x5da45c;

    FIELD(uint32_t, self, 0x1a0) = 0xffffffff;
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1bc) = 0;
    FIELD(uint8_t, self, 0x209) = 0;
    CALL_STD(0x5c3e67, self + 0x20c, 0xd8, 8, 0x4638e0, 0x463a40);

    FIELD(uint32_t, self, 0x8f0) = 0xffffffff;
    CALL_STD(0x5c3e67, self + 0x8f4, 0x1c, 4, 0x463d30, 0x482db0);
    CALL_THIS(0x462c70, self + 0x964);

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
    CALL_THIS(0x46a8e0, self + 0xa78);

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

    r1 = CALL_THIS(0x40e960, str1, 0x5ec3d8, alloc12);
    r2 = CALL_THIS(0x40e960, str2, 0x5eb5e0, alloc13);
    CALL_CDECL(0x40eed0, (uint32_t)&stk[1], r2, r1);
    CALL_THIS(*(uint32_t *)FIELD(uint32_t, edi, 0), edi, stk[1], stk[2], stk[3], stk[4]);
    CALL_THIS(0x402850, str2, 1);
    CALL_THIS(0x402850, str1, 1);

    stk[3] = 0x4636d1;
    stk[4] = 1;

    for (k = 0; k < 8; k++) FIELD(uint32_t, self, 0x8cc + 4 * k) = 0;

    {
        uint32_t *tbl = (uint32_t *)0x5db6e0;
        uint32_t *slot = (uint32_t *)(self + 0x8cc);
        uint8_t *elem = self + 0x20c;

        do {
            uint32_t len, i, val, a, b;
            const uint8_t *src = (const uint8_t *)0x5ec3c8;

            ((uint8_t *)&stk[1])[0] = *alloc13;
            CALL_THIS(0x402850, &stk[1], 0);

            len = 0;
            while (src[len] != 0) len++;

            if ((CALL_THIS(0x402980, &stk[1], len, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)stk[2];
                for (i = 0; i < len; i++) dst[i] = src[i];
                stk[3] = len;
                ((uint8_t *)stk[2])[len] = 0;
            }

            CALL_THIS(0x463ac0, elem, stk[1], stk[2], stk[3], stk[4]);

            a = tbl[0];
            b = tbl[1];
            FIELD(uint32_t, elem, 0xa0) = a;
            FIELD(uint32_t, elem, 0xa4) = b;
            CALL_THIS(0x46ff50, elem, 0, 9);

            val = slot[0];
            stk[4] = val;
            CALL_THIS(0x40e960, &stk[0], 0x5ec3c0, alloc13);
            CALL_THIS(0x46fc10, elem, stk[0], stk[1], stk[2], stk[3], stk[4]);

            tbl += 2;
            slot += 1;
            elem += 0xd8;
        } while ((int32_t)(uint32_t)tbl < 0x5db720);
    }

    {
        uint8_t *objp = gframe + 0x2c;
        uint32_t next, obj, vtable, fn;

        FIELD(uint32_t, objp, 4) = 0;
        FIELD(uint32_t, objp, 0) = 0x5db7e4;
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
                    uint32_t r = CALL_CDECL(0x4793d0, end, end, begin + 0xa0);
                    uint32_t oldend = FIELD(uint32_t, vec, 8);
                    CALL_STD(0x478450, r, oldend);
                    FIELD(uint32_t, vec, 8) = r;
                }
            }

            if (insert) {
                CALL_THIS(0x478170, vec, FIELD(uint32_t, vec, 8), 10 - cnt, (uint32_t)objp);
            }
        }

        next = FIELD(uint32_t, objp, 8);
        FIELD(uint32_t, objp, 0) = 0x5db7e4;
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
