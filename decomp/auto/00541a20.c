#include "../decomp.h"

typedef struct DStr {
    uint8_t c;          /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} DStr;
_Static_assert(offsetof(DStr, c) == 0 && offsetof(DStr, ptr) == 4 &&
               offsetof(DStr, len) == 8 && offsetof(DStr, cap) == 0xc, "DStr");

/* takes a string derived from param_2, strips everything up to and including the last '.', and stores the result into the output string; returns the output */
GAME_FN(0x541a20, CDECLCALL, uint8_t *, sub_541a20, (uint8_t *out, uint32_t param_2)) {
    DStr a = {0};
    DStr t = {0};
    uint32_t r, pos, n, e, len;
    uint8_t *p, *q;
    uint8_t cc;

    a.c = (uint8_t)param_2;
    CALL_THIS(0x402850, &a, 0);
    r = CALL_CDECL(0x541c30, &t, param_2);
    CALL_THIS(0x403f40, &a, r, 0, GAME_VAR(uint32_t, 0x5da354));
    p = t.ptr;
    if (p != 0) {
        cc = p[-1];
        if (cc == 0 || cc == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(cc - 1);
        }
    }

    {
        uint8_t *dot = (uint8_t *)guest_frame() + 0x38;
        *dot = 0x2e;
        pos = CALL_THIS(0x4220c0, &a, dot, GAME_VAR(uint32_t, 0x5da354), 1);
    }

    n = GAME_VAR(uint32_t, 0x5da354);
    if (pos == n) {
        p = a.ptr;
        if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
            CALL_THIS(0x402850, &a, 1);
            q = p;
            len = 0;
            while (*q++ != 0) len++;
            CALL_THIS(0x412b10, &a, p, len);
            p = a.ptr;
        }
        len = a.len;
        if (len < n) n = len;
        if (n != 0) {
            CALL_CDECL(0x5c38c0, p, p + n, len - n);
            e = a.len - n;
            if ((uint8_t)CALL_THIS(0x402980, &a, e, 0) != 0) {
                p = a.ptr;
                a.len = e;
                p[e] = 0;
            }
        }
    } else {
        p = a.ptr;
        n = pos + 1;
        if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
            CALL_THIS(0x402850, &a, 1);
            q = p;
            len = 0;
            while (*q++ != 0) len++;
            CALL_THIS(0x412b10, &a, p, len);
            p = a.ptr;
        }
        len = a.len;
        if (len < n) n = len;
        if (n != 0) {
            CALL_CDECL(0x5c38c0, p, p + n, len - n);
            e = a.len - n;
            if ((uint8_t)CALL_THIS(0x402980, &a, e, 0) != 0) {
                CALL_THIS(0x402960, &a, e);
            }
        }
    }

    *out = a.c;
    CALL_THIS(0x402850, out, 0);
    CALL_THIS(0x403f40, out, &a, 0, GAME_VAR(uint32_t, 0x5da354));
    CALL_THIS(0x402850, &a, 1);
    return out;
}
