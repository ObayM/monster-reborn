#include "../decomp.h"

static void Str_RepCopy_47ba00(uint8_t *dst, uint8_t *src, uint32_t count) {
    uint32_t n;
    for (n = count >> 2; n != 0; --n) {
        uint32_t v = FIELD(uint32_t, src, 0);
        FIELD(uint32_t, dst, 0) = v;
        src += 4;
        dst += 4;
    }
    for (n = count & 3; n != 0; --n) {
        uint8_t b = FIELD(uint8_t, src, 0);
        FIELD(uint8_t, dst, 0) = b;
        ++src;
        ++dst;
    }
}

/* assigns a counted shared string buffer to the string object at self+0x364 */
GAME_FN(0x47ba00, THISCALL, void, Str_Assign_47ba00,
        (uint8_t *self, uint32_t stackArg0, uint8_t *src, uint32_t len, uint32_t extra)) {
    uint32_t limit = GAME_VAR(uint32_t, 0x5da354);
    uint32_t n = (limit < len) ? limit : len;
    uint8_t *obj = self + 0x364;

    if ((void *)obj == (void *)STACK_ARGS(uint32_t, 0)) {
        uint32_t rem;
        uint32_t cut;

        if (FIELD(uint32_t, obj, 8) < n) {
            CALL_CDECL(0x5c1d02);
        }

        CALL_THIS(0x404230, obj);

        rem = FIELD(uint32_t, obj, 8) - n;
        cut = limit;
        if (rem < cut) {
            cut = rem;
        }

        if (cut != 0) {
            uint8_t *base = FIELD(uint8_t *, obj, 4);
            uint8_t *dst = base + n;
            uint32_t newlen;

            CALL_CDECL(0x5c38c0, dst, dst + cut, rem - cut);

            newlen = FIELD(uint32_t, obj, 8) - cut;
            if ((uint8_t)CALL_THIS(0x402980, obj, newlen, 0) != 0) {
                CALL_THIS(0x402960, obj, newlen);
            }
        }

        CALL_THIS(0x412bb0, obj, 0, 0);
    } else {
        if (n != 0 && n == len) {
            uint8_t *p = src != 0 ? src : (uint8_t *)0x5da40c;
            if (*(p - 1) < 0xfe) {
                uint8_t *p2;

                CALL_THIS(0x402850, obj, 1);

                p2 = src != 0 ? src : (uint8_t *)0x5da40c;
                FIELD(uint8_t *, obj, 4) = p2;
                FIELD(uint32_t, obj, 8) = len;
                FIELD(uint32_t, obj, 12) = extra;
                *(p2 - 1) = (uint8_t)(*(p2 - 1) + 1);
                goto cleanup;
            }
        }

        if ((uint8_t)CALL_THIS(0x402980, obj, n, 1) != 0) {
            uint8_t *s = src != 0 ? src : (uint8_t *)0x5da40c;
            uint8_t *d = FIELD(uint8_t *, obj, 4);

            Str_RepCopy_47ba00(d, s, n);
            CALL_THIS(0x402960, obj, n);
        }
    }

cleanup:
    if (src != 0) {
        uint8_t ref = *(src - 1);
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, src - 1);
        } else {
            *(src - 1) = (uint8_t)(ref - 1);
        }
    }
}
