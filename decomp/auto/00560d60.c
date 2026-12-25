#include "../decomp.h"

/* std::string::assign(n, ch): fill with n copies of ch, reusing or replacing storage */
GAME_FN(0x560d60, THISCALL, uint32_t, String_AssignFill, (uint32_t self, uint32_t n, int32_t chArg)) {
    uint8_t c = (uint8_t)chArg;
    uint8_t *p;
    uint32_t i, w;
    uint32_t addr, bufAddr;
    int needAlloc = 1;

    if (n == 0xffffffff) {
        CALL(String_ThrowLengthError);
        CALL(String_ThrowLengthError);
    } else if (n > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    p = FIELD(uint8_t *, self, 4);
    if (p == 0 || p[-1] == 0 || p[-1] == 0xff) {
        if (n == 0) {
            CALL(String_Tidy, self, 1);
            return self;
        }
        {
            uint32_t cap = FIELD(uint32_t, self, 0xc);
            if (cap <= 0x1f && n <= cap) {
                needAlloc = 0;
            } else {
                CALL(String_Tidy, self, 1);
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
        CALL(String_Grow, self, n);
    }

    p = FIELD(uint8_t *, self, 4);
    w = (uint32_t)c | ((uint32_t)c << 8);
    w = w | (w << 16);

    addr = (uint32_t)(uintptr_t)p;
    for (i = n >> 2; i != 0; i--) {
        *(volatile uint32_t *)(uintptr_t)addr = w;
        addr += 4;
    }
    for (i = n & 3; i != 0; i--) {
        *(volatile uint8_t *)(uintptr_t)addr = c;
        addr += 1;
    }

    bufAddr = (uint32_t)(uintptr_t)FIELD(uint8_t *, self, 4);
    FIELD(uint32_t, self, 8) = n;
    *(volatile uint8_t *)(uintptr_t)(bufAddr + n) = 0;
    return self;
}
