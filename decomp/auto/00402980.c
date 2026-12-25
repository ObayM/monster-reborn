#include "../decomp.h"

/* ref-counted string buffer: ensure capacity / release (CString-style AllocBuffer with shared-count check) */
GAME_FN(0x402980, THISCALL, uint8_t, String_Reserve, (uint8_t *self, uint32_t len, uint32_t exact)) {
    uint8_t *p;
    uint8_t c;
    uint8_t flag = (uint8_t)exact;

    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    p = FIELD(uint8_t *, self, 4);
    if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
        if (len != 0) {
            CALL(String_Grow, self, len);
            return 1;
        }
        p[-1] = (uint8_t)(p[-1] - 1);
        FIELD(uint32_t, self, 4) = 0;
        FIELD(uint32_t, self, 8) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
        return 0;
    }
    if (len == 0) {
        if (flag == 0) {
            if (p != 0) {
                FIELD(uint32_t, self, 8) = 0;
                *p = 0;
            }
            return 0;
        }
        if (p != 0) {
            c = p[-1];
            if (c != 0 && c != 0xff) {
                p[-1] = (uint8_t)(c - 1);
                FIELD(uint32_t, self, 4) = 0;
                FIELD(uint32_t, self, 8) = 0;
                FIELD(uint32_t, self, 0xc) = 0;
                return 0;
            }
            CALL(Mem_Free, p - 1);
        }
        FIELD(uint32_t, self, 4) = 0;
        FIELD(uint32_t, self, 8) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
        return 0;
    }
    if (flag != 0) {
        uint32_t cap = FIELD(uint32_t, self, 0xc);
        if (cap <= 0x1f && cap >= len) {
            return 1;
        }
        if (p != 0) {
            c = p[-1];
            if (c != 0 && c != 0xff) {
                p[-1] = (uint8_t)(c - 1);
                FIELD(uint32_t, self, 4) = 0;
                FIELD(uint32_t, self, 8) = 0;
                FIELD(uint32_t, self, 0xc) = 0;
                CALL(String_Grow, self, len);
                return 1;
            }
            CALL(Mem_Free, p - 1);
        }
        FIELD(uint32_t, self, 4) = 0;
        FIELD(uint32_t, self, 8) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
        CALL(String_Grow, self, len);
        return 1;
    }
    if (FIELD(uint32_t, self, 0xc) >= len) {
        return 1;
    }
    CALL(String_Grow, self, len);
    return 1;
}
