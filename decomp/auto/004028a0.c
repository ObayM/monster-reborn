#include "../decomp.h"

/* std::string-style append(const char *s, size_t n) on a refcounted string: [4]=data, [8]=len, [12]=cap */
GAME_FN(0x4028a0, THISCALL, uint32_t, String_AppendN_4028a0, (uint32_t self, uint8_t *src, uint32_t n)) {
    uint32_t newlen;
    uint8_t *ptr;
    uint8_t rc;
    uint32_t i;
    uint8_t *d;

    if (!(GAME_VAR(uint32_t, 0x5da354) - FIELD(uint32_t, self, 8) > n)) {
        CALL_CDECL(0x5c1ad6);
    }
    if (n == 0) {
        return self;
    }
    newlen = n + FIELD(uint32_t, self, 8);
    if (newlen > 0xfffffffd) {
        CALL_CDECL(0x5c1ad6);
    }
    ptr = FIELD(uint8_t *, self, 4);
    if (ptr == 0 || (rc = ptr[-1]) == 0 || rc == 0xff) {
        if (newlen == 0) {
            if (ptr == 0) {
                return self;
            }
            CALL_THIS(0x402960, self, 0);
            return self;
        }
        if (FIELD(uint32_t, self, 12) < newlen) {
            CALL_THIS(0x402aa0, self, newlen);
        }
    } else {
        if (newlen == 0) {
            ptr[-1] = (uint8_t)(rc - 1);
            FIELD(uint32_t, self, 4) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 12) = 0;
            return self;
        }
        CALL_THIS(0x402aa0, self, newlen);
    }
    d = FIELD(uint8_t *, self, 4) + FIELD(uint32_t, self, 8);
    for (i = n >> 2; i != 0; i--) {
        *(uint32_t *)d = *(uint32_t *)src;
        src += 4;
        d += 4;
    }
    for (i = n & 3; i != 0; i--) {
        *d++ = *src++;
    }
    ptr = FIELD(uint8_t *, self, 4);
    FIELD(uint32_t, self, 8) = newlen;
    ptr[newlen] = 0;
    return self;
}
