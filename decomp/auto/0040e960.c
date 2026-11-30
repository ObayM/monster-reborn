#include "../decomp.h"

/* basic_string-style constructor: copies a C string into the string object, taking the allocator byte from the second argument */
GAME_FN(0x40e960, THISCALL, uint8_t *, String_Construct_40e960, (uint8_t *self, const char *src, uint8_t *alloc)) {
    uint32_t len;
    const char *p;
    uint32_t cap;
    uint8_t *dst;
    uint32_t i;
    uint32_t rc;

    FIELD(uint8_t, self, 0) = *alloc;
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    p = src;
    len = 0;
    while (*p++ != 0) len++;
    if (len > 0xfffffffd) {
        CALL_CDECL(0x5c1ad6);
    }
    {
        uint8_t *buf = FIELD(uint8_t *, self, 4);
        int needAlloc = 0;
        if (buf == 0 || (rc = buf[-1]) == 0 || rc == 0xff) {
            if (len == 0) {
                CALL_THIS(0x402850, self, 1);
                return self;
            }
            cap = FIELD(uint32_t, self, 0xc);
            if (!(cap <= 0x1f && cap >= len)) {
                CALL_THIS(0x402850, self, 1);
                needAlloc = 1;
            }
        } else {
            if (len == 0) {
                buf[-1] = (uint8_t)(rc - 1);
                CALL_THIS(0x402850, self, 0);
                return self;
            }
            needAlloc = 1;
        }
        if (needAlloc) {
            CALL_THIS(0x402aa0, self, len);
        }
    }
    dst = FIELD(uint8_t *, self, 4);
    for (i = 0; i < len; i++) {
        dst[i] = (uint8_t)src[i];
    }
    FIELD(uint32_t, self, 8) = len;
    FIELD(uint8_t *, self, 4)[len] = 0;
    return self;
}
