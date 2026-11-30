#include "../decomp.h"

/* std::string-style assign(const string &str, pos, n) with refcounted buffer (MSVC6) */
GAME_FN(0x403f40, THISCALL, uint32_t, String_AssignSub_403f40, (uint32_t self, uint32_t str, uint32_t pos, uint32_t n)) {
    uint32_t cnt, len;
    if (FIELD(uint32_t, str, 8) < pos) {
        CALL_CDECL(0x5c1d02);
    }
    cnt = FIELD(uint32_t, str, 8) - pos;
    if (n < cnt) cnt = n;

    if (self == str) {
        uint32_t end, tail, k, p, nl;
        uint32_t lim = GAME_VAR(uint32_t, 0x5da354);
        end = cnt + pos;
        if (FIELD(uint32_t, self, 8) < end) {
            CALL_CDECL(0x5c1d02);
        }
        CALL_THIS(0x404230, self);
        tail = FIELD(uint32_t, self, 8) - end;
        k = lim;
        if (tail < k) k = tail;
        if (k != 0) {
            p = FIELD(uint32_t, self, 4) + end;
            CALL_CDECL(0x5c38c0, p, p + k, tail - k);
            nl = FIELD(uint32_t, self, 8) - k;
            if ((uint8_t)CALL_THIS(0x402980, self, nl, 0)) {
                FIELD(uint32_t, self, 8) = nl;
                FIELD(uint8_t, FIELD(uint32_t, self, 4), nl) = 0;
            }
        }
        k = pos;
        CALL_THIS(0x404230, self);
        len = FIELD(uint32_t, self, 8);
        if (len < pos) k = len;
        if (k == 0) return self;
        p = FIELD(uint32_t, self, 4);
        CALL_CDECL(0x5c38c0, p, p + k, len - k);
        nl = FIELD(uint32_t, self, 8) - k;
        if ((uint8_t)CALL_THIS(0x402980, self, nl, 0)) {
            CALL_THIS(0x402960, self, nl);
        }
        return self;
    }

    if (cnt != 0 && cnt == FIELD(uint32_t, str, 8)) {
        uint32_t sp = FIELD(uint32_t, str, 4);
        uint32_t tp;
        if (sp == 0) sp = 0x5da40c;
        if (FIELD(uint8_t, sp, (uint32_t)-1) < 0xfe) {
            tp = FIELD(uint32_t, self, 4);
            if (tp != 0) {
                uint8_t c = FIELD(uint8_t, tp, (uint32_t)-1);
                if (c == 0 || c == 0xff) {
                    CALL_CDECL(0x54a2d0, tp - 1);
                } else {
                    FIELD(uint8_t, tp, (uint32_t)-1) = (uint8_t)(c - 1);
                }
            }
            FIELD(uint32_t, self, 4) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 0xc) = 0;
            sp = FIELD(uint32_t, str, 4);
            if (sp == 0) sp = 0x5da40c;
            FIELD(uint32_t, self, 4) = sp;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, str, 8);
            FIELD(uint32_t, self, 0xc) = FIELD(uint32_t, str, 0xc);
            FIELD(uint8_t, sp, (uint32_t)-1) = (uint8_t)(FIELD(uint8_t, sp, (uint32_t)-1) + 1);
            return self;
        }
    }

    if ((uint32_t)CALL_CDECL(0x404220) < cnt) {
        CALL_CDECL(0x5c1ad6);
    }
    {
        uint32_t tp = FIELD(uint32_t, self, 4);
        int shared = 0;
        if (tp != 0) {
            uint8_t c = FIELD(uint8_t, tp, (uint32_t)-1);
            if (c != 0 && c != 0xff) shared = 1;
        }
        if (!shared) {
            if (cnt == 0) {
                CALL_THIS(0x402850, self, 1);
                return self;
            }
            if (!(FIELD(uint32_t, self, 0xc) < 0x20 && cnt <= FIELD(uint32_t, self, 0xc))) {
                CALL_THIS(0x402850, self, 1);
                CALL_THIS(0x402aa0, self, cnt);
            }
        } else {
            if (cnt == 0) {
                FIELD(uint8_t, tp, (uint32_t)-1) = (uint8_t)(FIELD(uint8_t, tp, (uint32_t)-1) - 1);
                CALL_THIS(0x402850, self, 0);
                return self;
            }
            CALL_THIS(0x402aa0, self, cnt);
        }
    }
    {
        uint32_t sp = FIELD(uint32_t, str, 4);
        uint32_t dp, i;
        if (sp == 0) sp = 0x5da40c;
        sp += pos;
        dp = FIELD(uint32_t, self, 4);
        for (i = 0; i < cnt; i++) {
            FIELD(uint8_t, dp, i) = FIELD(uint8_t, sp, i);
        }
        FIELD(uint32_t, self, 8) = cnt;
        FIELD(uint8_t, FIELD(uint32_t, self, 4), cnt) = 0;
    }
    return self;
}
