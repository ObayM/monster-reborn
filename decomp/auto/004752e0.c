#include "../decomp.h"

/* updates an indexed entry and forwards adjusted time data through embedded objects */
GAME_FN(0x4752e0, THISCALL, uint32_t, WarningWindow_DrawContents, (uint8_t *self, uint8_t *arg1)) {
    uint32_t idx;
    uint32_t arr[4];
    uint8_t *a;
    uint8_t *b;
    uint8_t *vt;
    uint8_t *base38;
    uint8_t *base70;
    uint32_t first_arg;
    uint8_t *c;
    uint8_t *c_vt;
    uint8_t *retptr;
    uint8_t *d;
    uint8_t *arg1_vt;
    uint32_t retD;
    uint32_t arr3_old;
    uint32_t cap;
    uint8_t *p18;
    uint32_t dividend;
    int32_t sv;
    int32_t q;
    int32_t r;
    uint32_t c_ret;

    a = (uint8_t *)FIELD(uint32_t, self, 0x60);
    idx = FIELD(uint32_t, self, 0xbc);
    b = self + 0x10;
    vt = (uint8_t *)FIELD(uint32_t, a, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), a, &idx);

    vt = (uint8_t *)FIELD(uint32_t, b, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), b, idx, 0xffffffffu);

    base38 = (uint8_t *)FIELD(uint32_t, self, 0x38);
    FIELD(uint32_t, base38, idx * 4) = 0;
    base70 = (uint8_t *)FIELD(uint32_t, self, 0x70);
    vt = (uint8_t *)FIELD(uint32_t, arg1, 0);
    first_arg = FIELD(uint32_t, base70, idx * 8 + 4);
    CALL_THIS(FIELD(uint32_t, vt, 0xc), arg1, first_arg, 0, 0, 0, 0, 0);

    c = self + 0x2b4;
    vt = (uint8_t *)FIELD(uint32_t, c, 0);
    retptr = (uint8_t *)CALL_THIS(FIELD(uint32_t, vt, 8), c);
    retptr += 0x18;
    arr[0] = FIELD(uint32_t, retptr, 0);
    arr[1] = FIELD(uint32_t, retptr, 4);
    arr[2] = FIELD(uint32_t, retptr, 8);
    arr[3] = FIELD(uint32_t, retptr, 0xc);

    d = self + 0xf0;
    vt = (uint8_t *)FIELD(uint32_t, d, 0);
    retD = CALL_THIS(FIELD(uint32_t, vt, 0x2c), d);

    arr3_old = arr[3];
    arr[1] = retD;
    cap = retD + 0x61u;
    if ((int32_t)arr3_old >= (int32_t)cap) {
        arr[3] = cap;
    }

    p18 = (uint8_t *)FIELD(uint32_t, self, 0x18);
    dividend = FIELD(uint32_t, p18, 4);
    sv = (int32_t)dividend;
    q = sv / 1000;
    r = sv % 1000;

    arg1_vt = (uint8_t *)FIELD(uint32_t, arg1, 0);
    c_vt = (uint8_t *)FIELD(uint32_t, c, 0);
    c_ret = CALL_THIS(FIELD(uint32_t, c_vt, 8), c);

    CALL_THIS(FIELD(uint32_t, arg1_vt, 0x4c), arg1, c_ret, (uint32_t)q, (uint32_t)r, arr, 0, 0);

    vt = (uint8_t *)FIELD(uint32_t, d, 0);
    return CALL_THIS(FIELD(uint32_t, vt, 0x14), d, arg1);
}
