#include "../decomp.h"

static int32_t sub_461c40_sar(int32_t v, unsigned n) {
    n &= 31u;
    if (v < 0)
        return (int32_t)~((~(uint32_t)v) >> n);
    return (int32_t)((uint32_t)v >> n);
}

static int32_t sub_461c40_div10(uint32_t v) {
    return ((int32_t)v) / 10;
}

/* computes a scaled width/height pair and alpha-like value from a lookup table according to mode */
GAME_FN(0x461c40, THISCALL, void, Panel_GetOpeningRect, (uint8_t *self, int32_t *out1, int32_t *out2, int32_t *out3, int32_t *out4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *slot10 = (int32_t *)(frame + 0x10);
    int32_t *slot14 = (int32_t *)(frame + 0x14);
    int32_t *slot18 = (int32_t *)(frame + 0x18);
    uint8_t *obj;
    uint32_t *vt;
    int32_t w, h, mode, c, t, d, q1, q2, cleared;
    uint32_t idx, sum;
    int32_t s;

    if (FIELD(int32_t, self, 0xc4) == 0)
        return;

    *(volatile int32_t *)slot10 = FIELD(int32_t, self, 0xbc);

    obj = (uint8_t *)*(uint32_t *)(self + 0x60);
    vt = (uint32_t *)*(uint32_t *)obj;
    CALL_THIS(vt[0], obj, slot10);

    {
        int32_t cur = *(volatile int32_t *)slot10;
        uint8_t *obj10 = self + 0x10;
        uint32_t *vt10 = (uint32_t *)*(uint32_t *)obj10;
        CALL_THIS(vt10[2], obj10, (uint32_t)cur, 0xffffffffu);
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)slot10;
        uint32_t *arr = (uint32_t *)*(uint32_t *)(self + 0x38);
        arr[index] = 0;
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)slot10;
        uint8_t *table = (uint8_t *)*(uint32_t *)(self + 0x70);
        uint8_t *obj3 = (uint8_t *)*(uint32_t *)(table + index * 8u + 4u);
        uint32_t *vt3 = (uint32_t *)*(uint32_t *)obj3;
        CALL_THIS(vt3[14], obj3, slot14, slot18);
    }

    w = *(volatile int32_t *)slot14;
    h = *(volatile int32_t *)slot18;

    out2[1] = 0;
    out2[0] = 0;
    out2[2] = w;
    out2[3] = h;

    mode = FIELD(int32_t, self, 0xc4);
    if (mode == 1) {
        c = FIELD(int32_t, self, 0xc0);
        if (c >= 0x80)
            c = 0x80;
        idx = ((uint32_t)c - 0x80u) & 0x1ffu;
    } else if (mode == 3) {
        c = FIELD(int32_t, self, 0xc0);
        sum = (uint32_t)c + 0x80u;
        s = (int32_t)sum;
        if (s >= 0x100)
            s = 0x100;
        idx = ((uint32_t)s - 0x80u) & 0x1ffu;
    } else if (mode == 5) {
        c = FIELD(int32_t, self, 0xc0);
        if (c >= 0x80)
            c = 0x80;
        idx = (0u - (uint32_t)c) & 0x1ffu;
    } else {
        return;
    }

    t = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + idx * 4u);
    d = (int32_t)(0x10000u - (uint32_t)t);

    if (mode == 3) {
        q1 = sub_461c40_div10((uint32_t)d * (uint32_t)w * 2u);
        out3[0] = (int32_t)((uint32_t)w - (uint32_t)sub_461c40_sar(q1, 16));
        q2 = sub_461c40_div10((uint32_t)d * (uint32_t)h * 2u);
        out3[1] = (int32_t)((uint32_t)h - (uint32_t)sub_461c40_sar(q2, 16));
        out4[0] = sub_461c40_sar((int32_t)(0x100u - (uint32_t)d), 8);
        out1[0] = sub_461c40_sar(q1, 17);
        out1[1] = sub_461c40_sar(q2, 17);
        return;
    }

    q1 = sub_461c40_div10((uint32_t)d * (uint32_t)w * 2u);
    out3[0] = (int32_t)((uint32_t)w + (uint32_t)sub_461c40_sar(q1, 16));
    q2 = sub_461c40_div10((uint32_t)d * (uint32_t)h * 2u);
    out3[1] = (int32_t)((uint32_t)h + (uint32_t)sub_461c40_sar(q2, 16));

    cleared = (int32_t)((uint32_t)t & 0xffffff00u);
    if (cleared < 0xff00)
        t = sub_461c40_sar(t, 8);
    else
        t = 0xff;

    out4[0] = t;
    out1[0] = (int32_t)(0u - (uint32_t)sub_461c40_sar(q1, 17));
    out1[1] = (int32_t)(0u - (uint32_t)sub_461c40_sar(q2, 17));
}
