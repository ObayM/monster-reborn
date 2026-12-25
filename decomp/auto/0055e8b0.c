#include "../decomp.h"

/* string-like object: releases its sub-object, then erases the first min(len, global) chars of the buffer */
GAME_FN(0x55e8b0, THISCALL, uint32_t, sub_55e8b0, (uint32_t *self)) {
    uint32_t n, len, rem, buf;
    uint8_t c;
    uint32_t *vt;

    if (self[1] == 0) return 0;
    vt = (uint32_t *)self[0];
    if ((uint8_t)CALL_THIS(vt[0x1c / 4], self) != 0) {
        vt = (uint32_t *)self[0];
        CALL_THIS(vt[0x14 / 4], self);
    }
    if (self[1] != 0) {
        uint32_t *obj = (uint32_t *)self[1];
        CALL_STD(((uint32_t *)obj[0])[2], obj);
        self[1] = 0;
    }
    buf = self[3];
    n = GAME_VAR(uint32_t, String_NoPosition);
    if (buf != 0 && (c = FIELD(uint8_t, buf, -1)) != 0 && c != 0xff) {
        const char *p = (const char *)buf;
        uint32_t l = 0;
        FIELD(uint8_t, buf, -1) = (uint8_t)(c - 1);
        self[3] = 0;
        self[4] = 0;
        self[5] = 0;
        while (p[l] != 0) l++;
        CALL(String_AssignN, self + 2, buf, l);
    }
    len = self[4];
    if (len < n) n = len;
    if (n == 0) return 0;
    CALL(memmove_5c38c0, self[3], self[3] + n, len - n);
    rem = self[4] - n;
    if (rem > 0xfffffffd) CALL(Xlen_5c1ad6);
    buf = self[3];
    if (buf != 0 && (c = FIELD(uint8_t, buf, -1)) != 0 && c != 0xff) {
        if (rem == 0) {
            FIELD(uint8_t, buf, -1) = (uint8_t)(c - 1);
            CALL(RefString_Release, self + 2, 0);
            return 0;
        }
        CALL(String_Copy, self + 2, rem);
    } else {
        if (rem == 0) {
            if (buf == 0) return 0;
            self[4] = 0;
            FIELD(uint8_t, buf, 0) = 0;
            return 0;
        }
        if (self[5] < rem) CALL(String_Copy, self + 2, rem);
    }
    self[4] = rem;
    FIELD(uint8_t, self[3], rem) = 0;
    return 0;
}
