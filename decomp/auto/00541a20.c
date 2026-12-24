#include "../decomp.h"

typedef struct DStr {
    uint8_t c;          /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} DStr;
_Static_assert(offsetof(DStr, ptr) == 4 && offsetof(DStr, len) == 8 && offsetof(DStr, cap) == 0xc, "DStr");

static uint32_t str_len_541a20(const uint8_t *s) {
    const uint8_t *p = s;
    while (*p != 0) p++;
    return (uint32_t)(p - s);
}

GAME_FN(0x541a20, CDECLCALL, uint8_t *, Str_GetExt_541a20, (uint8_t *out, uint32_t param_2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    DStr *a = (DStr *)(frame + 0x04);
    DStr *t = (DStr *)(frame + 0x14);
    uint32_t r, pos, g1, g2, g3, alen, n, cnt, newlen, plen;
    uint8_t *p, *ap;
    uint8_t rc;

    *(uint32_t *)(frame + 0x00) = 0;
    a->c = (uint8_t)param_2;
    CALL_THIS(0x402850, a, 0);

    r = CALL_CDECL(0x541c30, t, param_2);
    CALL_THIS(0x403f40, a, r, 0, GAME_VAR(uint32_t, 0x5da354));

    p = t->ptr;
    if (p != 0) {
        rc = p[-1];
        if (rc == 0 || rc == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(rc - 1);
        }
    }

    g1 = GAME_VAR(uint32_t, 0x5da354);
    *(uint8_t *)(frame + 0x38) = 0x2e;
    pos = CALL_THIS(0x4220c0, a, (uint8_t *)(frame + 0x38), g1, 1);
    g2 = GAME_VAR(uint32_t, 0x5da354);

    if (pos == g2) {
        p = a->ptr;
        if (p != 0) {
            rc = p[-1];
            if (rc != 0 && rc != 0xff) {
                CALL_THIS(0x402850, a, 1);
                plen = str_len_541a20(p);
                CALL_THIS(0x412b10, a, p, plen);
            }
        }
        ap = a->ptr;
        alen = a->len;
        n = g2;
        if (alen < n) n = alen;
        if (n != 0) {
            cnt = alen - n;
            CALL_CDECL(0x5c38c0, ap, ap + n, cnt);
            newlen = a->len - n;
            if ((uint8_t)CALL_THIS(0x402980, a, newlen, 0) != 0) {
                p = a->ptr;
                a->len = newlen;
                p[newlen] = 0;
            }
        }
    } else {
        p = a->ptr;
        n = pos + 1;
        if (p != 0) {
            rc = p[-1];
            if (rc != 0 && rc != 0xff) {
                CALL_THIS(0x402850, a, 1);
                plen = str_len_541a20(p);
                CALL_THIS(0x412b10, a, p, plen);
            }
        }
        ap = a->ptr;
        alen = a->len;
        if (alen < n) n = alen;
        if (n != 0) {
            cnt = alen - n;
            CALL_CDECL(0x5c38c0, ap, ap + n, cnt);
            newlen = a->len - n;
            if ((uint8_t)CALL_THIS(0x402980, a, newlen, 0) != 0) {
                CALL_THIS(0x402960, a, newlen);
            }
        }
    }

    *(uint8_t *)out = a->c;
    CALL_THIS(0x402850, out, 0);
    g3 = GAME_VAR(uint32_t, 0x5da354);
    CALL_THIS(0x403f40, out, a, 0, g3);
    *(uint32_t *)(frame + 0x00) = 1;
    CALL_THIS(0x402850, a, 1);
    return out;
}
