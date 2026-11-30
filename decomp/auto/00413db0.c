#include "../decomp.h"

/* calls a virtual method on this, passing a string built from "Mege/y/" and the argument */
GAME_FN(0x413db0, THISCALL, uint32_t, sub_413db0_413db0, (uint32_t *self, uint32_t arg)) {
    uint32_t t2[4];
    uint32_t t1[4];
    uint32_t buf[4];
    uint8_t dummy[4];
    uint32_t a, b, r;
    char *p;
    char c;

    a = CALL_THIS(0x40e960, t1, arg, (uint32_t)&arg);
    b = CALL_THIS(0x40e960, t2, 0x5eb5e0, (uint32_t)&dummy[3]);
    CALL_THIS(0x40eed0, buf, (uint32_t)buf, b, a);
    r = CALL_THIS(*(uint32_t *)*self, self, buf[0], buf[1], buf[2], buf[3]);

    p = (char *)t2[1];
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == -1) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = c - 1;
        }
    }
    p = (char *)t1[1];
    t2[1] = 0;
    t2[2] = 0;
    t2[3] = 0;
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == -1) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = c - 1;
        }
    }
    return r;
}
