#include "../decomp.h"

/* computes a pair of scaled sizes/offsets and an alpha-like value from a table, based on mode at +0xc4 and counter at +0xc0 */
GAME_FN(0x461c40, THISCALL, void, sub_461c40, (uint8_t *self, int32_t *out1, int32_t *out2, int32_t *out3, int32_t *out4)) {
    int32_t local10, local14, local18;
    int32_t w, h, mode, v, idx, t, d, q1, q2;

    if (FIELD(int32_t, self, 0xc4) == 0)
        return;

    local10 = FIELD(int32_t, self, 0xbc);
    {
        uint32_t *obj = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(((uint32_t *)*obj)[0], obj, &local10);
    }
    {
        uint32_t *vt = *(uint32_t **)(self + 0x10);
        CALL_THIS(vt[2], self + 0x10, local10, -1);
    }
    FIELD(uint32_t *, self, 0x38)[local10] = 0;
    {
        uint8_t *tbl = FIELD(uint8_t *, self, 0x70);
        uint32_t *obj = *(uint32_t **)(tbl + local10 * 8 + 4);
        CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj, &local14, &local18);
    }
    out2[1] = 0;
    out2[0] = 0;
    out2[2] = local14;
    out2[3] = local18;
    w = local14;
    h = local18;

    mode = FIELD(int32_t, self, 0xc4);
    if (mode == 3) {
        v = FIELD(int32_t, self, 0xc0) + 0x80;
        if (v >= 0x100) v = 0x100;
        v -= 0x80;
        idx = v & 0x1ff;
        t = (int32_t)GAME_VAR(uint32_t, 0xa52ee8 + idx * 4);
        d = 0x10000 - t;
        q1 = (int32_t)((uint32_t)d * (uint32_t)w * 2u) / 10;
        out3[0] = w - (q1 >> 16);
        q2 = (int32_t)((uint32_t)d * (uint32_t)h * 2u) / 10;
        out3[1] = h - (q2 >> 16);
        out4[0] = (0x100 - d) >> 8;
        out1[0] = q1 >> 17;
        out1[1] = q2 >> 17;
        return;
    }
    if (mode == 1) {
        v = FIELD(int32_t, self, 0xc0);
        if (v >= 0x80) v = 0x80;
        v += -0x80;
    } else if (mode == 5) {
        v = FIELD(int32_t, self, 0xc0);
        if (v >= 0x80) v = 0x80;
        v = -v;
    } else {
        return;
    }
    idx = v & 0x1ff;
    t = (int32_t)GAME_VAR(uint32_t, 0xa52ee8 + idx * 4);
    d = 0x10000 - t;
    q1 = (int32_t)((uint32_t)d * (uint32_t)w * 2u) / 10;
    out3[0] = (q1 >> 16) + w;
    q2 = (int32_t)((uint32_t)d * (uint32_t)h * 2u) / 10;
    out3[1] = (q2 >> 16) + h;
    if ((int32_t)(t & ~0xff) < 0xff00)
        t = t >> 8;
    else
        t = 0xff;
    out4[0] = t;
    out1[0] = -(q1 >> 17);
    out1[1] = -(q2 >> 17);
}
