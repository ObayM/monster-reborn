#include "../decomp.h"

/* reads a block via two global objects' vtable methods, then calls this->vtbl[1](param, buf, size) and returns its result */
GAME_FN(0x483150, THISCALL, uint32_t, sub_483150_483150, (uint32_t *self, uint32_t param)) {
    int32_t a;
    volatile uint32_t b[4];   /* list nodes, read again after each store */
    volatile uint32_t c[6];
    uint32_t size, buf, res, obj, t;

    a = 0x1188;
    b[1] = 0xa53cc0;
    b[0] = 0x5db618;
    b[3] = 0;
    b[2] = 0;
    obj = GAME_VAR(uint32_t, 0x5f32f0);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, (uint32_t)b, (uint32_t)&a);

    t = (uint32_t)(a + 7);
    t = t + (((int32_t)t >> 31) & 7);
    size = (uint32_t)(((int32_t)t >> 3) * 9 + 4);

    c[0] = 0x5daf40;
    c[5] = (uint32_t)c;
    c[4] = (uint32_t)c;
    buf = CALL_CDECL(0x54a1d0, size);
    c[1] = buf;
    c[2] = 1;
    c[3] = size;

    obj = GAME_VAR(uint32_t, 0x5f301c);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, b[1], (uint32_t)a, c[1]);

    res = CALL_THIS(((uint32_t *)*self)[1], self, param, c[1], size);

    c[0] = 0x5daf40;
    if (c[4] != 0) {
        if (c[4] == (uint32_t)c) {
            CALL_CDECL(0x54a2d0, c[1]);
        } else {
            FIELD(uint32_t, c[4], 0x14) = c[5];
            FIELD(uint32_t, c[5], 0x10) = c[4];
        }
        c[5] = 0;
        c[4] = 0;
    }

    c[1] = 0;
    c[3] = 0;
    c[0] = 0x5daf3c;
    b[0] = 0x5db618;
    if (b[2] != 0) {
        if (b[2] == (uint32_t)b) {
            CALL_CDECL(0x54a2d0, b[1]);
        } else {
            FIELD(uint32_t, b[2], 0xc) = b[3];
            FIELD(uint32_t, b[3], 0x8) = b[2];
        }
    }
    return res;
}
