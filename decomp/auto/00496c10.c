#include "../decomp.h"

/* clamps a rect (or this's own rect when NULL) against this's bounds at +0x0c..+0x18, writes result to out */
GAME_FN(0x496c10, THISCALL, int32_t *, Rect_Clamp_496c10, (uint8_t *self, int32_t *out, int32_t *in)) {
    int32_t a, b, c, d;
    if (in == NULL) {
        in = (int32_t *)(self + 0xc);
        a = FIELD(int32_t, self, 0xc);
        b = in[1];
        c = in[2];
    } else {
        a = in[0];
        b = in[1];
        c = in[2];
    }
    d = in[3];
    if (FIELD(int32_t, self, 0xc) > a) a = FIELD(int32_t, self, 0xc);
    if (FIELD(int32_t, self, 0x14) < c) c = FIELD(int32_t, self, 0x14);
    if (FIELD(int32_t, self, 0x10) > b) b = FIELD(int32_t, self, 0x10);
    if (FIELD(int32_t, self, 0x18) < d) d = FIELD(int32_t, self, 0x18);
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    return out;
}
