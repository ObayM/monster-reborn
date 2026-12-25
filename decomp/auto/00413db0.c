#include "../decomp.h"

/* builds a string from "Mege/y/" and the argument, passes it by value to a virtual method on this, then releases temporaries */
GAME_FN(0x413db0, THISCALL, uint32_t, sub_413db0, (uint32_t *self, uint32_t arg)) {
    uint32_t t1[4] = {0, 0, 0, 0};
    uint32_t t2[4] = {0, 0, 0, 0};
    uint32_t buf[4] = {0, 0, 0, 0};
    uint8_t alloc2 = 0;
    uint32_t a, b, r;
    uint8_t *p;
    uint8_t c;

    a = CALL(String_Construct, t1, arg, (uint32_t)&arg);
    b = CALL(String_Construct, t2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&alloc2);
    CALL(StrCopyAppend_40eed0, (uint32_t)buf, b, a);
    r = CALL_THIS(*(uint32_t *)(*self), self, buf[0], buf[1], buf[2], buf[3]);

    p = (uint8_t *)t2[1];
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }

    p = (uint8_t *)t1[1];
    t2[1] = 0;
    t2[2] = 0;
    t2[3] = 0;
    if (p != 0) {
        c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    return r;
}
