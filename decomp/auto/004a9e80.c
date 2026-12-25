#include "../decomp.h"

/* resets a GDI-backed object: frees DC/bitmap, releases child objects, trims the string buffer at +0x44, clears state */
GAME_FN(0x4a9e80, THISCALL, uint32_t, sub_4a9e80, (uint8_t *self)) {
    uint32_t limit, len, n, newlen;
    uint8_t *str;
    uint32_t obj;

    if (FIELD(uint32_t, self, 0x34) != 0) {
        FIELD(uint8_t, self, 0x7b) = 0;
        if (FIELD(uint32_t, self, 0x38) != 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da038), FIELD(uint32_t, self, 0x38));
            FIELD(uint32_t, self, 0x38) = 0;
        }
        if (FIELD(uint32_t, self, 0x34) != 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da03c), FIELD(uint32_t, self, 0x34));
            FIELD(uint32_t, self, 0x34) = 0;
        }
    }
    if (FIELD(uint8_t, self, 0x7b) != 0) {
        uint32_t t = FIELD(uint32_t, self, 0x74);
        if (t == 4 || t == 0xa || t == 0xb || t == 0xc || t == 0xd) {
            CALL(sub_54a2d0, FIELD(uint32_t, self, 0x10));
        }
        FIELD(uint8_t, self, 0x7b) = 0;
    }

    obj = FIELD(uint32_t, self, 4);
    if (obj != 0) {
        CALL_STD(FIELD(uint32_t, *(uint32_t *)obj, 8), obj);
        FIELD(uint32_t, self, 4) = 0;
    }
    obj = FIELD(uint32_t, self, 8);
    if (obj != 0) {
        CALL_STD(FIELD(uint32_t, *(uint32_t *)obj, 8), obj);
        FIELD(uint32_t, self, 8) = 0;
    }

    str = (uint8_t *)FIELD(uint32_t, self, 0x48);
    limit = GAME_VAR(uint32_t, 0x5da354);
    if (str != 0 && str[-1] != 0 && str[-1] != 0xff) {
        const uint8_t *p = str;
        CALL(RefString_Release, self + 0x44, 1);
        while (*p) p++;
        CALL(String_AssignN, self + 0x44, str, (uint32_t)(p - str));
    }

    len = FIELD(uint32_t, self, 0x4c);
    n = len < limit ? len : limit;
    if (n != 0) {
        uint32_t base = FIELD(uint32_t, self, 0x48);
        CALL(memmove_5c38c0, base, base + n, len - n);
        newlen = FIELD(uint32_t, self, 0x4c) - n;
        if ((CALL(StrBuf_Reserve, self + 0x44, newlen, 0) & 0xff) != 0) {
            uint32_t b = FIELD(uint32_t, self, 0x48);
            FIELD(uint32_t, self, 0x4c) = newlen;
            FIELD(uint8_t, (uint8_t *)b, newlen) = 0;
        }
    }

    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint8_t, self, 0x30) = 0;
    FIELD(uint8_t, self, 0xc) = 0;
    return 0;
}
