#include "../decomp.h"

#define VT_45e9f0(o, i) (((uint32_t *)FIELD(uint32_t, (o), 0))[i])

static uint32_t Prep_45e9f0(char *self, uint32_t *tmp) {
    char *esi = self + 0x10;
    char *o = FIELD(char *, esi, 0x50);
    CALL_THIS(VT_45e9f0(o, 0), o, tmp);
    CALL_THIS(VT_45e9f0(esi, 2), esi, *tmp, 0xffffffff);
    FIELD(uint32_t, FIELD(char *, esi, 0x28), *tmp * 4) = 0;
    return FIELD(uint32_t, FIELD(char *, esi, 0x60), *tmp * 8 + 4);
}

/* draws the scrolling banner/number panel onto the renderer passed in */
GAME_FN(0x45e9f0, THISCALL, void, sub_45e9f0, (char *self, char *r)) {
    int32_t off = 0;
    int32_t mode = FIELD(int32_t, self, 0xa0);
    int32_t i, idx, v, a, val;
    uint32_t tmp;
    int32_t vals[4];
    uint32_t offs[4] = {0xc, 0x34, 0x4c, 0x24};
    uint32_t ids[4] = {1, 6, 9, 4};

    if (mode == 3) {
        int32_t s = FIELD(int32_t, self, 0xa8);
        int32_t ab = (int32_t)(((uint32_t)s ^ (uint32_t)(s >> 31)) - (uint32_t)(s >> 31));
        int32_t m = 0x80;
        int32_t d;
        if (!(ab > 0x80)) m = ab;
        d = 400 - FIELD(int32_t, self, 0xe0);
        off = (int32_t)((uint32_t)((d / 2) * m) << 1);
    } else if (mode > 3) {
        int32_t d = 400 - FIELD(int32_t, self, 0xe0);
        off = (int32_t)((uint32_t)(d / 2) << 8);
    }

    for (i = 0; i < 800; i += 200) {
        int32_t o = off;
        if (i >= 400) o = -o;
        idx = ((FIELD(int32_t, self, 0xb4) + o) / 0x300) % 6;
        tmp = idx + 0x21;
        val = Prep_45e9f0(self, &tmp);
        CALL_THIS(VT_45e9f0(r, 3), r, val, i, 0, 0, 0, 0);
        if (i == 0 || i == 600) {
            tmp = 0x26 - idx;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, i, FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        }
    }

    for (i = 0; i < 800; i += 200) {
        int32_t o = off;
        if (i < 400) o = -o;
        idx = ((o + FIELD(int32_t, self, 0xac)) / 0x300) % 6;
        tmp = idx + 0x21;
        val = Prep_45e9f0(self, &tmp);
        CALL_THIS(VT_45e9f0(r, 3), r, val, i, FIELD(uint32_t, self, 0x100), 0, 0, 0);
        if (i == 0 || i == 600) {
            tmp = 0x26 - idx;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, i, 0x12c, 0, 0, 0);
        }
    }

    for (i = 0; i < 4; i++) {
        a = FIELD(int32_t, FIELD(char *, self, 0x18), offs[i]);
        vals[i] = a;
        tmp = ids[i];
        val = Prep_45e9f0(self, &tmp);
        CALL_THIS(VT_45e9f0(r, 0x13), r, val, a / 1000, a % 1000, 0, 0, 0);
    }

    v = 0x100;
    if (mode == 1) {
        int32_t t = (int32_t)((uint32_t)FIELD(int32_t, self, 0xa8) << 8);
        t = (t + ((t >> 31) & 7)) >> 3;
        v = t + 0x100;
        if (v < 0x100) v = 0x100;
    }
    if (mode == 2) {
        int32_t t = (int32_t)((uint32_t)FIELD(int32_t, self, 0xa8) << 8);
        t = (t + ((t >> 31) & 7)) >> 3;
        v = 0x200 - t;
        if (v < 0x100) v = 0x100;
    }
    if (mode == 3) {
        int32_t s = FIELD(int32_t, self, 0xa8);
        int32_t ab = (int32_t)(((uint32_t)s ^ (uint32_t)(s >> 31)) - (uint32_t)(s >> 31));
        if (ab > 0x80) ab = 0x80;
        v = (int32_t)((uint32_t)(0x80 - ab) << 1);
    }

    if (mode <= 3) {
        if (v == 0x200) {
            tmp = 8;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        } else if (v > 0x100) {
            v -= 0x100;
            tmp = 7;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
            tmp = 8;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 6), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), v, 0, 0, 0);
        } else if (v == 0x100) {
            tmp = 7;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        } else if (v != 0) {
            tmp = 7;
            val = Prep_45e9f0(self, &tmp);
            CALL_THIS(VT_45e9f0(r, 6), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), v, 0, 0, 0);
        }
    }

    if (CALL_CDECL(0x44b980)) {
        CALL_THIS(VT_45e9f0(r, 0x14), r, self + 0x1e0, 400, 0x10, 0, 0x100);
        CALL_THIS(VT_45e9f0(r, 0x14), r, self + 0x104, 400, 0x248, 0, 0x100);
    }
}
