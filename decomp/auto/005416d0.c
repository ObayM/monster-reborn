#include "../decomp.h"

/* Strips the filename from a path string, leaving the directory part, or appends a backslash if there is none. Returns 1 if nothing was done, 0 otherwise. */
GAME_FN(0x5416d0, CDECLCALL, uint32_t, Path_StripFileName_5416d0, (uint8_t *self)) {
    uint32_t buf[4];
    uint8_t *p;
    uint8_t *last;
    uint8_t *prev;
    uint8_t *end;
    uint32_t flag;
    uint32_t r;
    uint8_t c;

    if (FIELD(uint32_t, self, 8) == 0) {
        return 1;
    }
    CALL_THIS(0x44ee30, self);
    p = FIELD(uint8_t *, self, 4);
    {
        uint32_t t = CALL_THIS(0x421d20, self, buf, 0, 2);
        const uint8_t *s = (const uint8_t *)0x5eca48;
        uint32_t n = 0;
        while (s[n] != 0) n++;
        r = CALL_THIS(0x4796e0, t, 0, FIELD(uint32_t, t, 8), 0x5eca48, n);
    }
    CALL_THIS(0x402850, buf, 1);
    if ((r & 0xffffffffu) == 0) {
        p += 2;
        if (*p == 0) {
            return 1;
        }
        flag = 0;
        while ((c = *p) != 0) {
            if (flag) {
                flag = 0;
                p++;
                continue;
            }
            if (GAME_VAR(uint8_t, 0xa59841 + c) & 4) {
                flag = 1;
                p++;
                continue;
            }
            flag = 0;
            if (c == 0x5c || c == 0x2f) {
                p++;
                break;
            }
            p++;
        }
    }
    last = NULL;
    prev = NULL;
    flag = 0;
    while ((c = *p) != 0) {
        if (flag) {
            flag = 0;
            p++;
            continue;
        }
        if (GAME_VAR(uint8_t, 0xa59841 + c) & 4) {
            flag = 1;
            p++;
            continue;
        }
        flag = 0;
        if (c == 0x5c || c == 0x2f) {
            prev = last;
            last = p;
        }
        p++;
    }

    if (flag || p[-1] == 0x5c || p[-1] == 0x2f) {
        uint32_t edi, ebx, len, avail;
        uint8_t *d;
        if (prev == NULL) {
            return 1;
        }
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            CALL_THIS(0x402980, self, FIELD(uint32_t, self, 8), 0);
        }
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL) {
            d[-1] = 0xff;
        }
        end = NULL;
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL) {
            end = d + FIELD(uint32_t, self, 8);
        }
        ebx = (uint32_t)end;
        p = prev + 1;
        CALL_THIS(0x44ee30, self);
        if (p == NULL) {
            edi = 0;
        } else {
            edi = (uint32_t)p - FIELD(uint32_t, self, 4);
        }
        if (ebx != 0) {
            ebx = ebx - (uint32_t)p;
        }
        if (FIELD(uint32_t, self, 8) < edi) {
            CALL_CDECL(0x5c1d02);
        }
        CALL_THIS(0x404230, self);
        len = FIELD(uint32_t, self, 8);
        avail = len - edi;
        if (avail < ebx) {
            ebx = avail;
        }
        if (ebx != 0) {
            uint32_t base = FIELD(uint32_t, self, 4);
            CALL_CDECL(0x5c38c0, base + edi, base + ebx + edi, len - ebx - edi);
            edi = FIELD(uint32_t, self, 8) - ebx;
            if ((uint8_t)CALL_THIS(0x402980, self, edi, 0) != 0) {
                uint32_t dd = FIELD(uint32_t, self, 4);
                FIELD(uint32_t, self, 8) = edi;
                FIELD(uint8_t, dd, edi) = 0;
            }
        }
        return 0;
    } else if (last == NULL) {
        uint32_t len = FIELD(uint32_t, self, 8);
        uint32_t nl;
        if (GAME_VAR(uint32_t, 0x5da354) - len <= 1) {
            CALL_CDECL(0x5c1ad6);
        }
        nl = FIELD(uint32_t, self, 8) + 1;
        if ((uint8_t)CALL_THIS(0x402980, self, nl, 0) != 0) {
            FIELD(uint8_t, FIELD(uint32_t, self, 8) + FIELD(uint32_t, self, 4), 0) = 0x5c;
            FIELD(uint32_t, self, 8) = nl;
            FIELD(uint8_t, nl + FIELD(uint32_t, self, 4), 0) = 0;
        }
        return 0;
    } else {
        uint8_t *d;
        uint32_t ebx, pos;
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            CALL_THIS(0x402980, self, FIELD(uint32_t, self, 8), 0);
        }
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL) {
            d[-1] = 0xff;
        }
        ebx = 0;
        d = FIELD(uint8_t *, self, 4);
        if (d != NULL) {
            ebx = (uint32_t)d + FIELD(uint32_t, self, 8);
        }
        last = last + 1;
        CALL_THIS(0x44ee30, self);
        if (last == NULL) {
            pos = 0;
        } else {
            pos = (uint32_t)last - FIELD(uint32_t, self, 4);
        }
        if (ebx == 0) {
            CALL_THIS(0x412bb0, self, pos, 0);
        } else {
            CALL_THIS(0x412bb0, self, pos, ebx - (uint32_t)last);
        }
        return 0;
    }
}
