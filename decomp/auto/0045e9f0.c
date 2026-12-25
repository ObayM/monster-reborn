#include "../decomp.h"

#define VT_45e9f0(o, i) (((uint32_t *)FIELD(uint32_t, (o), 0))[i])

static uint32_t Prep_45e9f0(char *self, uint32_t *tmp) {
    char *esi = self + 0x10;
    char *o = FIELD(char *, esi, 0x50);
    uint32_t id;

    CALL_THIS(VT_45e9f0(o, 0), o, tmp);
    id = *tmp;
    CALL_THIS(VT_45e9f0(esi, 2), esi, id, 0xffffffff);
    FIELD(uint32_t, FIELD(char *, esi, 0x28), id * 4) = 0;
    return FIELD(uint32_t, FIELD(char *, esi, 0x60), id * 8 + 4);
}

/* draws the race HUD elements (position markers, timers and digits) through the renderer */
GAME_FN(0x45e9f0, THISCALL, void, Janken_DrawBorders, (char *self, char *r_arg)) {
    char *r = r_arg;
    uint32_t *tmp = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t off = 0;
    int32_t mode = FIELD(int32_t, self, 0xa0);
    int32_t i;
    uint32_t val;

    if (mode == 3) {
        int32_t s = FIELD(int32_t, self, 0xa8);
        uint32_t sign = (uint32_t)(s < 0 ? 0xffffffffu : 0u);
        int32_t ab = (int32_t)(((uint32_t)s ^ sign) - sign);
        int32_t m = 0x80;
        int32_t d;
        if (!(ab > 0x80)) m = ab;
        d = (int32_t)(0x190u - (uint32_t)FIELD(int32_t, self, 0xe0));
        off = (int32_t)(((uint32_t)(d / 2) * (uint32_t)m) << 1);
    } else if (mode > 3) {
        int32_t d = (int32_t)(0x190u - (uint32_t)FIELD(int32_t, self, 0xe0));
        off = (int32_t)((uint32_t)(d / 2) << 8);
    }

    for (i = 0; i < 800; i += 200) {
        int32_t o = off;
        int32_t x;
        int32_t idx;
        if (i >= 400) o = (int32_t)(0u - (uint32_t)o);
        x = (int32_t)((uint32_t)FIELD(int32_t, self, 0xb4) + (uint32_t)o);
        idx = (x / 0x300) % 6;
        *tmp = (uint32_t)(idx + 0x21);
        val = Prep_45e9f0(self, tmp);
        CALL_THIS(VT_45e9f0(r, 3), r, val, (uint32_t)i, 0, 0, 0, 0);
        if (i == 0 || i == 600) {
            *tmp = (uint32_t)(0x26 - idx);
            val = Prep_45e9f0(self, tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, (uint32_t)i, FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        }
    }

    for (i = 0; i < 800; i += 200) {
        int32_t o = off;
        int32_t x;
        int32_t idx;
        if (i < 400) o = (int32_t)(0u - (uint32_t)o);
        x = (int32_t)((uint32_t)FIELD(int32_t, self, 0xac) + (uint32_t)o);
        idx = (x / 0x300) % 6;
        *tmp = (uint32_t)(idx + 0x21);
        val = Prep_45e9f0(self, tmp);
        CALL_THIS(VT_45e9f0(r, 3), r, val, (uint32_t)i, FIELD(uint32_t, self, 0x100), 0, 0, 0);
        if (i == 0 || i == 600) {
            *tmp = (uint32_t)(0x26 - idx);
            val = Prep_45e9f0(self, tmp);
            CALL_THIS(VT_45e9f0(r, 3), r, val, (uint32_t)i, 0x12c, 0, 0, 0);
        }
    }

    {
        static const uint32_t offs[4] = {0xc, 0x34, 0x4c, 0x24};
        static const uint32_t ids[4] = {1, 6, 9, 4};
        for (i = 0; i < 4; i++) {
            int32_t a;
            *tmp = ids[i];
            a = FIELD(int32_t, FIELD(char *, self, 0x18), offs[i]);
            val = Prep_45e9f0(self, tmp);
            CALL_THIS(VT_45e9f0(r, 0x13), r, val, (uint32_t)(a / 1000), (uint32_t)(a % 1000), 0, 0, 0);
        }
    }

    mode = FIELD(int32_t, self, 0xa0);
    {
        int32_t v = 0x100;
        if (mode == 1) {
            int32_t t = (int32_t)((uint32_t)FIELD(int32_t, self, 0xa8) << 8);
            int32_t q = t / 8;
            v = (int32_t)((uint32_t)q + 0x100u);
            if (v < 0x100) v = 0x100;
        }
        if (mode == 2) {
            int32_t t = (int32_t)((uint32_t)FIELD(int32_t, self, 0xa8) << 8);
            int32_t q = t / 8;
            v = (int32_t)(0x200u - (uint32_t)q);
            if (v < 0x100) v = 0x100;
        }
        if (mode == 3) {
            int32_t s = FIELD(int32_t, self, 0xa8);
            uint32_t sign = (uint32_t)(s < 0 ? 0xffffffffu : 0u);
            int32_t ab = (int32_t)(((uint32_t)s ^ sign) - sign);
            if (ab > 0x80) ab = 0x80;
            v = (int32_t)(((uint32_t)0x80u - (uint32_t)ab) << 1);
        }

        if (mode <= 3) {
            if (v == 0x200) {
                *tmp = 8;
                val = Prep_45e9f0(self, tmp);
                CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
            } else if (v > 0x100) {
                v -= 0x100;
                *tmp = 7;
                val = Prep_45e9f0(self, tmp);
                CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
                *tmp = 8;
                val = Prep_45e9f0(self, tmp);
                CALL_THIS(VT_45e9f0(r, 6), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), (uint32_t)v, 0, 0, 0);
            } else if (v == 0x100) {
                *tmp = 7;
                val = Prep_45e9f0(self, tmp);
                CALL_THIS(VT_45e9f0(r, 3), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
            } else if (v != 0) {
                *tmp = 7;
                val = Prep_45e9f0(self, tmp);
                CALL_THIS(VT_45e9f0(r, 6), r, val, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), (uint32_t)v, 0, 0, 0);
            }
        }
    }

    if (CALL(Duel_IsNetGame)) {
        CALL_THIS(VT_45e9f0(r, 0x14), r, self + 0x1e0, 0x190, 0x10, 0, 0x100);
        CALL_THIS(VT_45e9f0(r, 0x14), r, self + 0x104, 0x190, 0x248, 0, 0x100);
    }
}
