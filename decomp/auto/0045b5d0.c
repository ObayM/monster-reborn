#include "../decomp.h"

/* vector<uint32_t>::operator= (begin at 0x4, end at 0x8, capacity end at 0xc) */
GAME_FN(0x45b5d0, THISCALL, uint32_t, Vector32_Assign_45b5d0, (uint32_t *self, uint32_t *other)) {
    uint32_t *ob, *oe, *tb, *p, *q, *mid;
    uint32_t osz, tsz;
    if (self == other) return (uint32_t)self;
    ob = (uint32_t *)FIELD(uint32_t, other, 4);
    osz = ob ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)ob) >> 2) : 0;
    tb = (uint32_t *)FIELD(uint32_t, self, 4);
    tsz = tb ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 8) - (int32_t)(uint32_t)tb) >> 2) : 0;
    if (osz <= tsz) {
        oe = (uint32_t *)FIELD(uint32_t, other, 8);
        p = ob; q = tb;
        while (p != oe) { *q = *p; p++; q++; }
        if (FIELD(uint32_t, other, 4) == 0) {
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4);
        } else {
            int32_t n = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)n * 4;
        }
        return (uint32_t)self;
    }
    osz = ob ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)ob) >> 2) : 0;
    tsz = tb ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 0xc) - (int32_t)(uint32_t)tb) >> 2) : 0;
    if (osz <= tsz) {
        uint32_t cur = tb ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 8) - (int32_t)(uint32_t)tb) >> 2) : 0;
        mid = ob + cur;
        p = ob; q = tb;
        while (p != mid) { *q = *p; p++; q++; }
        oe = (uint32_t *)FIELD(uint32_t, other, 8);
        q = (uint32_t *)FIELD(uint32_t, self, 8);
        p = mid;
        while (p != oe) {
            if (q) *q = *p;
            p++; q++;
        }
        if (FIELD(uint32_t, other, 4) == 0) {
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4);
        } else {
            int32_t n = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)n * 4;
        }
        return (uint32_t)self;
    }
    CALL_CDECL(0x54a2d0, tb);
    {
        int32_t n;
        uint32_t *nb, *c;
        if (FIELD(uint32_t, other, 4) == 0) n = 0;
        else n = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
        if (n < 0) n = 0;
        nb = (uint32_t *)CALL_CDECL(0x54a1d0, (uint32_t)n * 4);
        FIELD(uint32_t, self, 4) = (uint32_t)nb;
        oe = (uint32_t *)FIELD(uint32_t, other, 8);
        c = nb;
        for (p = (uint32_t *)FIELD(uint32_t, other, 4); p != oe; p++) {
            if (c) *c = *p;
            c++;
        }
        FIELD(uint32_t, self, 8) = (uint32_t)c;
        FIELD(uint32_t, self, 0xc) = (uint32_t)c;
    }
    return (uint32_t)self;
}
