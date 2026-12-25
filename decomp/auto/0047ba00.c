#include "../decomp.h"

/* copies bytes four at a time, then the remaining few */
static void Str_RepCopy(uint8_t *dst, uint8_t *src, uint32_t count)
{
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
GAME_FN(0x47ba00, THISCALL, void, JapaneseText_SetHangingChars,
        (uint8_t *self, uint32_t stackArg0, uint8_t *src, uint32_t len, uint32_t extra)) {
    uint32_t limit = String_NoPosition;
    uint32_t n = (limit < len) ? limit : len;
    uint8_t *obj = self + 0x364;

    if ((void *)obj == (void *)STACK_ARGS(uint32_t, 0)) {
        uint32_t rem;
        uint32_t cut;

        if (FIELD(uint32_t, obj, 8) < n) {
            CALL(String_ThrowOutOfRange);
        }

        CALL(Str_Unshare, obj);

        rem = FIELD(uint32_t, obj, 8) - n;
        cut = limit;
        if (rem < cut) {
            cut = rem;
        }

        if (cut != 0) {
            uint8_t *base = FIELD(uint8_t *, obj, 4);
            uint8_t *dst = base + n;
            uint32_t newlen;

            CALL(Mem_MoveBytes, dst, dst + cut, rem - cut);

            newlen = FIELD(uint32_t, obj, 8) - cut;
            if ((uint8_t)CALL(String_Reserve, obj, newlen, 0) != 0) {
                CALL(String_SetLength, obj, newlen);
            }
        }

        CALL(String_Erase, obj, 0, 0);
    } else {
        if (n != 0 && n == len) {
            uint8_t *p = src != 0 ? src : (uint8_t *)ADDR(String_Empty);
            if (*(p - 1) < 0xfe) {
                uint8_t *p2;

                CALL(String_Tidy, obj, 1);

                p2 = src != 0 ? src : (uint8_t *)ADDR(String_Empty);
                FIELD(uint8_t *, obj, 4) = p2;
                FIELD(uint32_t, obj, 8) = len;
                FIELD(uint32_t, obj, 12) = extra;
                *(p2 - 1) = (uint8_t)(*(p2 - 1) + 1);
                goto cleanup;
            }
        }

        if ((uint8_t)CALL(String_Reserve, obj, n, 1) != 0) {
            uint8_t *s = src != 0 ? src : (uint8_t *)ADDR(String_Empty);
            uint8_t *d = FIELD(uint8_t *, obj, 4);

            Str_RepCopy(d, s, n);
            CALL(String_SetLength, obj, n);
        }
    }

cleanup:
    if (src != 0) {
        uint8_t ref = *(src - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, src - 1);
        } else {
            *(src - 1) = (uint8_t)(ref - 1);
        }
    }
}
