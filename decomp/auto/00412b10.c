#include "../decomp.h"

/* std::string-style assign(const char *src, size_t n) on a ref-counted string */
GAME_FN(0x412b10, THISCALL, uint32_t, String_AssignN_412b10, (uint32_t self, const uint8_t *src, uint32_t n)) {
    uint8_t *buf;
    uint8_t rc;
    uint32_t cnt;
    uint32_t *d32;
    const uint32_t *s32;
    uint8_t *d8;
    const uint8_t *s8;

    if (n > 0xfffffffdu) {
        CALL_CDECL(0x5c1ad6);
    }
    buf = FIELD(uint8_t *, self, 4);
    if (buf == 0 || (rc = buf[-1]) == 0 || rc == 0xff) {
        if (n == 0) {
            CALL_THIS(0x402850, self, 1);
            return self;
        }
        if (!(FIELD(uint32_t, self, 0xc) <= 0x1f && n <= FIELD(uint32_t, self, 0xc))) {
            CALL_THIS(0x402850, self, 1);
            CALL_THIS(0x402aa0, self, n);
        }
    } else {
        if (n == 0) {
            buf[-1] = (uint8_t)(rc - 1);
            FIELD(uint32_t, self, 4) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 0xc) = 0;
            return self;
        }
        CALL_THIS(0x402aa0, self, n);
    }
    d32 = FIELD(uint32_t *, self, 4);
    s32 = (const uint32_t *)src;
    for (cnt = n >> 2; cnt != 0; cnt--) {
        *d32++ = *s32++;
    }
    d8 = (uint8_t *)d32;
    s8 = (const uint8_t *)s32;
    for (cnt = n & 3; cnt != 0; cnt--) {
        *d8++ = *s8++;
    }
    FIELD(uint32_t, self, 8) = n;
    FIELD(uint8_t *, self, 4)[n] = 0;
    return self;
}
