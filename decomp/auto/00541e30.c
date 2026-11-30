#include "../decomp.h"

/* In-place MBCS-aware lowercase of a ref-counted string object (copy-on-write first) */
GAME_FN(0x541e30, CDECLCALL, void, String_MakeLower_541e30, (uint8_t *self)) {
    uint8_t *data = FIELD(uint8_t *, self, 4);
    if (data != NULL && data[-1] != 0 && data[-1] != 0xff) {
        uint32_t len = FIELD(uint32_t, self, 8);
        if (len > 0xfffffffd) {
            CALL_CDECL(0x5c1ad6);
        }
        uint8_t *d = FIELD(uint8_t *, self, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            if (len == 0) {
                uint8_t f = d[-1];
                f--;
                d[-1] = f;
                CALL_THIS(0x402850, self, len);
                goto after;
            }
            CALL_THIS(0x402aa0, self, len);
        } else {
            if (len == 0) {
                if (d != NULL) {
                    CALL_THIS(0x402960, self, len);
                }
            } else if (FIELD(uint32_t, self, 0xc) < len) {
                CALL_THIS(0x402aa0, self, len);
            }
        }
    }
after:
    if (FIELD(uint8_t *, self, 4) != NULL) {
        FIELD(uint8_t *, self, 4)[-1] = 0xff;
    }
    uint8_t *p = FIELD(uint8_t *, self, 4);
    uint8_t lead = 0;
    for (;;) {
        uint8_t *d = FIELD(uint8_t *, self, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            CALL_THIS(0x402980, self, FIELD(uint32_t, self, 8), 0);
        }
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL) {
            d[-1] = 0xff;
        }
        d = FIELD(uint8_t *, self, 4);
        uint8_t *end;
        if (d == NULL) {
            end = NULL;
        } else {
            end = d + FIELD(uint32_t, self, 8);
        }
        if (p == end) break;
        if (lead) {
            lead = 0;
            p++;
        } else {
            uint8_t c = *p;
            if (GAME_VAR(uint8_t, 0xa59841 + c) & 4) {
                lead = 1;
                p++;
            } else {
                lead = 0;
                uint32_t r = CALL_CDECL(0x5c4193, (uint32_t)(int32_t)(int8_t)c);
                *p = (uint8_t)r;
                p++;
            }
        }
    }
}
