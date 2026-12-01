#include "../decomp.h"

/* constructor for the deck-edit screen object: initialises sub-objects, loads background and font, sets up 8 child widgets and a 10-entry vector */
GAME_FN(0x463420, THISCALL, uint8_t *, DeckScreen_Ctor_463420, (uint8_t *self)) {
    uint8_t d12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t d13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t str1[4] = {0, 0, 0, 0};
    uint32_t str2[4] = {0, 0, 0, 0};
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t obj[4];
    uint8_t *vec;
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
    CALL_THIS(0x486050, edi + 0x7c, (uint32_t)&d12);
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
    FIELD(uint8_t, self, 0xa68) = d12;
    FIELD(uint32_t, self, 0xa70) = 0;
    FIELD(uint32_t, self, 0xa74) = 0;
    CALL_THIS(0x46a8e0, self + 0xa78);

    FIELD(uint32_t, self, 0xbe4) = 0;
    FIELD(uint8_t, self, 0xbe0) = d12;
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

    r1 = CALL_THIS(0x40e960, str1, 0x5ec3d8, (uint32_t)&d12);
    r2 = CALL_THIS(0x40e960, str2, 0x5eb5e0, (uint32_t)&d13);
    CALL_CDECL(0x40eed0, (uint32_t)tmp, r2, r1);
    CALL_THIS(*(uint32_t *)FIELD(uint32_t, edi, 0), edi, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL_THIS(0x402850, str2, 1);
    CALL_THIS(0x402850, str1, 1);

    {
        uint32_t *tbl = (uint32_t *)0x5db6e0;
        uint32_t *slot = (uint32_t *)(self + 0x8cc);
        uint8_t *elem = self + 0x20c;
        for (k = 0; k < 8; k++) slot[k] = 0;
        do {
            uint32_t t[4] = {0, 0, 0, 0};
            uint32_t u[4] = {0, 0, 0, 0};
            uint32_t len, val;
            const char *src = (const char *)0x5ec3c8;
            ((uint8_t *)t)[0] = d13;
            CALL_THIS(0x402850, t, 0);
            len = 0;
            while (src[len] != 0) len++;
            if ((CALL_THIS(0x402980, t, len, 1) & 0xff) != 0) {
                char *dst = (char *)t[1];
                uint32_t i;
                for (i = 0; i < len; i++) dst[i] = src[i];
                t[2] = len;
                ((char *)t[1])[len] = 0;
            }
            CALL_THIS(0x463ac0, elem, t[0], t[1], t[2], t[3]);
            {
                uint32_t a = tbl[0], b = tbl[1];
                FIELD(uint32_t, elem, 0xa0) = a;
                FIELD(uint32_t, elem, 0xa4) = b;
            }
            CALL_THIS(0x46ff50, elem, 0, 9);
            val = *slot;
            CALL_THIS(0x40e960, u, 0x5ec3c0, (uint32_t)&d13);
            CALL_THIS(0x46fc10, elem, u[0], u[1], u[2], u[3], val);
            tbl += 2;
            slot += 1;
            elem += 0xd8;
        } while ((int32_t)(uint32_t)tbl < 0x5db720);
    }

    obj[1] = 0;
    obj[0] = 0x5db7e4;
    obj[3] = 0;
    obj[2] = 0;

    vec = self + 0xa68;
    {
        uint32_t begin = FIELD(uint32_t, vec, 4);
        int do_insert = 0;
        uint32_t cnt = 0;
        if (begin == 0) {
            do_insert = 1;
            cnt = 0;
        } else {
            uint32_t end = FIELD(uint32_t, vec, 8);
            uint32_t sz = (uint32_t)((int32_t)(end - begin) >> 4);
            if (sz < 10) {
                do_insert = 1;
                cnt = (uint32_t)((int32_t)(FIELD(uint32_t, vec, 8) - begin) >> 4);
            } else if (sz != 10) {
                uint32_t r = CALL_CDECL(0x4793d0, end, end, begin + 0xa0);
                CALL_STD(0x478450, r, FIELD(uint32_t, vec, 8));
                FIELD(uint32_t, vec, 8) = r;
            }
        }
        if (do_insert) {
            CALL_THIS(0x478170, vec, FIELD(uint32_t, vec, 8), 10 - cnt, (uint32_t)obj);
        }
    }

    obj[0] = 0x5db7e4;
    if (obj[2] != 0) {
        if (obj[2] == (uint32_t)obj) {
            if (obj[1] != 0) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)obj[1], obj[1], 1);
            }
        } else {
            *(uint32_t *)(obj[2] + 0xc) = obj[3];
            *(uint32_t *)(obj[3] + 8) = obj[2];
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
