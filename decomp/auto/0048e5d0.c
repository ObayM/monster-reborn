#include "../decomp.h"

/* copies the wrapper's refcounted string into out, truncating to a global length limit and sharing the buffer when untruncated */
typedef struct GameStr GameStr;
struct GameStr {
    uint8_t flag;      /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint8_t *buf;      /* 0x04  NUL-terminated; buf[-1] is refcount, NULL means static empty String_Empty */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(GameStr, flag) == 0 && offsetof(GameStr, buf) == 4 &&
               offsetof(GameStr, len) == 8 && offsetof(GameStr, cap) == 0xc, "GameStr");

GAME_FN(0x48e5d0, THISCALL, GameStr *, CopyTruncatedString_48e5d0, (uint8_t *self, GameStr *out)) {
    GameStr *src = (GameStr *)(self + 8);
    uint32_t lim = GAME_VAR(uint32_t, String_NoPosition);
    uint32_t srcLen;
    uint32_t n;

    out->flag = src->flag;
    out->buf = 0;
    out->len = 0;
    out->cap = 0;

    srcLen = src->len;
    n = srcLen;
    if (lim < n) {
        n = lim;
    }

    if (out == src) {
        uint32_t rem;
        uint32_t cnt;
        if (n != 0) {
            CALL(Xran_5c1d02);
        }
        CALL(Str_Unshare, out);
        rem = out->len - n;
        cnt = lim;
        if (rem < cnt) {
            cnt = rem;
        }
        if (cnt != 0) {
            uint8_t *buf = out->buf;
            uint32_t newlen;
            CALL(memmove_5c38c0, buf + n, buf + n + cnt, rem - cnt);
            newlen = out->len - cnt;
            if ((CALL(StrBuf_Reserve, out, newlen, 0) & 0xff) != 0) {
                CALL(sub_402960, out, newlen);
            }
        }
        CALL(Str_Unshare, out);
        return out;
    }

    if (n != 0 && n == srcLen) {
        uint8_t *sbuf = src->buf ? src->buf : (uint8_t *)String_Empty;
        if (sbuf[-1] < 0xfe) {
            uint8_t *sbuf2;
            CALL(RefString_Release, out, 1);
            sbuf2 = src->buf ? src->buf : (uint8_t *)String_Empty;
            out->buf = sbuf2;
            out->len = src->len;
            out->cap = src->cap;
            sbuf2[-1] = (uint8_t)(sbuf2[-1] + 1);
            return out;
        }
    }

    if ((CALL(StrBuf_Reserve, out, n, 1) & 0xff) != 0) {
        uint8_t *sbuf = src->buf ? src->buf : (uint8_t *)String_Empty;
        uint8_t *dbuf = out->buf;
        uint32_t i;
        for (i = 0; i < n; i++) {
            dbuf[i] = sbuf[i];
        }
        dbuf = out->buf;
        out->len = n;
        dbuf[n] = 0;
    }
    return out;
}
