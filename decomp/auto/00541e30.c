#include "../decomp.h"

/* In-place MBCS-aware lowercase of a ref-counted string object (copy-on-write first) */
GAME_FN(0x541e30, CDECLCALL, void, String_MakeLower, (uint8_t *self)) {
    uint8_t *data = FIELD(uint8_t *, self, 4);
    if (data != NULL && data[-1] != 0 && data[-1] != 0xff) {
        uint32_t len = FIELD(uint32_t, self, 8);
        if (len > 0xfffffffd) {
            CALL(String_ThrowLengthError);
        }
        uint8_t *d = FIELD(uint8_t *, self, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            if (len == 0) {
                uint8_t f = d[-1];
                f--;
                d[-1] = f;
                CALL(String_Tidy, self, len);
                goto after;
            }
            CALL(String_Grow, self, len);
        } else {
            if (len == 0) {
                if (d != NULL) {
                    CALL(String_SetLength, self, len);
                }
            } else if (FIELD(uint32_t, self, 0xc) < len) {
                CALL(String_Grow, self, len);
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
            CALL(String_Reserve, self, FIELD(uint32_t, self, 8), 0);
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
            if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
                lead = 1;
                p++;
            } else {
                lead = 0;
                uint32_t r = CALL(Crt_ToLower, (uint32_t)(int32_t)(int8_t)c);
                *p = (uint8_t)r;
                p++;
            }
        }
    }
}
