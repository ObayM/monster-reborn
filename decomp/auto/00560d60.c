#include "../decomp.h"

/* string assign(n, ch): fill the string with n copies of ch, reallocating or releasing shared storage as needed */
GAME_FN(0x560d60, THISCALL, uint32_t, String_AssignFill_560d60, (uint32_t self, uint32_t n, int32_t chArg)) {
    uint8_t c = (uint8_t)chArg;
    uint8_t *p;
    uint32_t i, w;
    int needAlloc = 1;

    if (n == 0xffffffff) {
        CALL_CDECL(0x5c1ad6);
        CALL_CDECL(0x5c1ad6);
    } else if (n > 0xfffffffd) {
        CALL_CDECL(0x5c1ad6);
    }

    p = FIELD(uint8_t *, self, 4);
    if (p == 0 || p[-1] == 0 || p[-1] == 0xff) {
        if (n == 0) {
            CALL_THIS(0x402850, self, 1);
            return self;
        }
        {
            uint32_t cap = FIELD(uint32_t, self, 0xc);
            if (cap <= 0x1f && n <= cap) {
                needAlloc = 0;
            } else {
                CALL_THIS(0x402850, self, 1);
            }
        }
    } else {
        uint8_t rc = p[-1];
        if (n == 0) {
            p[-1] = (uint8_t)(rc - 1);
            FIELD(uint32_t, self, 4) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 0xc) = 0;
            return self;
        }
    }
    if (needAlloc) {
        CALL_THIS(0x402aa0, self, n);
    }

    p = FIELD(uint8_t *, self, 4);
    w = (uint32_t)c | ((uint32_t)c << 8);
    w = w | (w << 16);
    for (i = n >> 2; i != 0; i--) {
        *(uint32_t *)p = w;
        p += 4;
    }
    for (i = n & 3; i != 0; i--) {
        *p++ = c;
    }
    FIELD(uint32_t, self, 8) = n;
    FIELD(uint8_t *, self, 4)[n] = 0;
    return self;
}
