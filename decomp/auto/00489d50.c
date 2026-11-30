#include "../decomp.h"

/* message handler: on msg 0x100 (key down) updates several UI entries via vtable calls, otherwise updates one entry */
static void Tail_489d50(uint8_t *t, uint32_t *a1, uint32_t *s, int32_t v, int off) {
    uint32_t *o = FIELD(uint32_t *, t, 0x100);
    uint8_t *b = t + 0xb0;
    uint32_t *vt;
    uint32_t tbl;
    CALL_THIS(((uint32_t *)*o)[0], o, (uint32_t)s);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, b, 0))[2], b, s[0], 0xffffffff);
    FIELD(uint32_t, FIELD(uint8_t *, t, 0xd8), s[0] * 4) = 0;
    vt = (uint32_t *)*a1;
    tbl = FIELD(uint32_t, FIELD(uint8_t *, t, 0x110), s[0] * 8 + 4);
    CALL_THIS(vt[off], a1, tbl, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);
}

GAME_FN(0x489d50, THISCALL, void, sub_489d50_489d50, (uint8_t *t, uint32_t *a1, int32_t a2, int32_t msg)) {
    uint32_t s[3];
    uint32_t o4, o8;
    uint32_t *g = GAME_VAR(uint32_t *, 0x5f33e0);
    uint8_t *b = t + 0xb0;

    CALL_THIS(((uint32_t *)*g)[1], g, (uint32_t)&o4, (uint32_t)&o8);
    s[0] = (uint32_t)a1;
    s[1] = (uint32_t)a2;
    s[2] = (uint32_t)msg;

    if (msg == 0x100) {
        int32_t v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), 4);
        uint32_t *vt;
        uint32_t r;
        uint32_t sw;
        s[2] = (uint32_t)v;
        vt = (uint32_t *)*a1;
        r = CALL_THIS(0x417f40, b, 0);
        CALL_THIS(vt[3], a1, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);

        sw = GAME_VAR(uint32_t, 0x5eb610);
        s[0] = sw;
        if (sw == 0) {
            v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), 0xc);
            s[2] = (uint32_t)v;
            vt = (uint32_t *)*a1;
            r = CALL_THIS(0x417f40, b, 1);
            CALL_THIS(vt[3], a1, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);
        } else if (sw == 0x10 || sw == 0x18 || sw == 0x20) {
            int32_t k;
            v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), 0x14);
            s[2] = (uint32_t)v;
            vt = (uint32_t *)*a1;
            r = CALL_THIS(0x417f40, b, 2);
            CALL_THIS(vt[3], a1, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);
            k = ((int32_t)s[0] + (((int32_t)s[0] >> 31) & 7)) >> 3;
            v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), k * 8 + 0xc);
            s[0] = (uint32_t)(k + 1);
            s[2] = (uint32_t)v;
            Tail_489d50(t, a1, s, v, 3);
        }

        s[0] = (GAME_VAR(uint8_t, 0xa54db4) == 0) + 6;
        v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), (int32_t)s[0] * 8 + 4);
        s[2] = (uint32_t)v;
        Tail_489d50(t, a1, s, v, 0x13);

        if (GAME_VAR(uint8_t, 0xa54dae) != 0) {
            s[0] = 8;
            v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), 0x44);
            s[2] = (uint32_t)v;
            Tail_489d50(t, a1, s, v, 0x13);
        }

        if ((int32_t)s[1] >= 2) {
            int32_t e = (int32_t)s[1] - 2;
            uint32_t *o;
            uint32_t tbl;
            v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), e * 8 + 0xc);
            s[0] = (uint32_t)(e + 1);
            o = FIELD(uint32_t *, t, 0x100);
            CALL_THIS(((uint32_t *)*o)[0], o, (uint32_t)s);
            CALL_THIS(((uint32_t *)FIELD(uint32_t, b, 0))[2], b, s[0], 0xffffffff);
            FIELD(uint32_t, FIELD(uint8_t *, t, 0xd8), s[0] * 4) = 0;
            tbl = FIELD(uint32_t, FIELD(uint8_t *, t, 0x110), s[0] * 8 + 4);
            vt = (uint32_t *)*a1;
            CALL_THIS(vt[0x12], a1, tbl, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0x80, 0, 0, 0);
        }
    } else {
        int32_t v = FIELD(int32_t, FIELD(uint8_t *, t, 0xb8), 4);
        uint32_t *o = FIELD(uint32_t *, t, 0x100);
        uint32_t *vt;
        uint32_t tbl;
        s[2] = 0;
        CALL_THIS(((uint32_t *)*o)[0], o, (uint32_t)&s[2]);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, b, 0))[2], b, s[2], 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, t, 0xd8), s[2] * 4) = 0;
        vt = (uint32_t *)*a1;
        tbl = FIELD(uint32_t, FIELD(uint8_t *, t, 0x110), s[2] * 8 + 4);
        CALL_THIS(vt[6], a1, tbl, (uint32_t)(v / 1000), (uint32_t)(v % 1000), (uint32_t)msg, 0, 0, 0);
    }
}
