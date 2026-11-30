#include "../decomp.h"

/* HTML-ish text tokenizer: fetches next char/token from the markup stream, handling <BR>, <B>, <FONT size= color=> etc. */
GAME_FN(0x45a610, THISCALL, uint32_t, Text_NextChar_45a610, (uint8_t *self, uint32_t *out)) {
    uint32_t local_8;
    uint8_t *p;

    if (FIELD(uint32_t, self, 0x374) != 0) {
        *out = FIELD(uint32_t, self, 0x374);
        FIELD(uint32_t, self, 0x374) = 0;
        return FIELD(uint32_t, self, 0x378);
    }
    if (FIELD(uint8_t *, self, 0x39c) != 0) {
        *out = *FIELD(uint8_t *, self, 0x39c);
        p = FIELD(uint8_t *, self, 0x39c) + 1;
        FIELD(uint8_t *, self, 0x39c) = p;
        if (*p == 0) {
            FIELD(uint32_t, self, 0x39c) = 0;
        }
        return 0;
    }
    uint32_t cur = (uint32_t)(self + 0xe4);
    for (;;) {
        uint8_t c = *FIELD(uint8_t *, self, 0xe4);
        if (c == 0) return 2;
        if (c != '<') goto plain;
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5eb5d8)) return 1;
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe94)) {
            FIELD(uint32_t, self, 0xd8) = 0;
            return 1;
        }
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe8c)) return 2;
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe88)) {
            FIELD(uint8_t, self, 0xd4) = 1;
            continue;
        }
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe80)) {
            FIELD(uint8_t, self, 0xd4) = 0;
            continue;
        }
        if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe78)) {
            CALL_THIS(0x43c2d0, self + 0xa4, FIELD(uint32_t, self, 0xac), 1, self + 0x98);
            CALL_THIS(0x43c2d0, self + 0xb4, FIELD(uint32_t, self, 0xbc), 1, self + 0x9c);
            CALL_THIS(0x43c2d0, self + 0xc4, FIELD(uint32_t, self, 0xcc), 1, self + 0xa0);
            for (;;) {
                if (CALL_STD(0x564680, cur)) return 3;
                if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe70)) {
                    if (CALL_STD(0x45aa70, cur, (uint32_t)&local_8)) return 3;
                    int32_t v = (int32_t)local_8;
                    int32_t b = FIELD(int32_t, self, 0x94);
                    int32_t r;
                    switch (v) {
                    case 0: r = b; break;
                    case 1: r = (b * 3) / 2; break;
                    case 2: r = b << 1; break;
                    case 3: r = b * 3; break;
                    case 4: r = b << 2; break;
                    case -4: r = (b + ((b >> 31) & 3)) >> 2; break;
                    case -3: r = b / 3; break;
                    case -2: r = b / 2; break;
                    case -1: r = (b << 1) / 3; break;
                    default: r = b * v; break;
                    }
                    FIELD(int32_t, self, 0x9c) = r;
                    continue;
                }
                if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe68)) {
                    if (CALL_STD(0x45aa90, cur, (uint32_t)(self + 0xa0))) return 3;
                    continue;
                }
                if ((uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe64)) break;
            }
            continue;
        }
        if (!(uint8_t)CALL_STD(0x45aa50, cur, 0x5ebe5c)) goto plain;
        if (FIELD(uint32_t, self, 0xa8) != 0 &&
            ((FIELD(uint32_t, self, 0xac) - FIELD(uint32_t, self, 0xa8)) & 0xfffffffcu) != 0) {
            FIELD(uint32_t, self, 0x98) = FIELD(uint32_t *, self, 0xac)[-1];
            FIELD(uint32_t, self, 0xac) -= 4;
            FIELD(uint32_t, self, 0x9c) = FIELD(uint32_t *, self, 0xbc)[-1];
            FIELD(uint32_t, self, 0xbc) -= 4;
            FIELD(uint32_t, self, 0xa0) = FIELD(uint32_t *, self, 0xcc)[-1];
            FIELD(uint32_t, self, 0xcc) -= 4;
        }
        continue;
    plain:
        *out = *FIELD(uint8_t *, self, 0xe4);
        FIELD(uint8_t *, self, 0xe4) += 1;
        if (*out == 10) continue;
        if (*out != 13) return 0;
        FIELD(uint32_t, self, 0xe0) += 1;
    }
}
