#include "../decomp.h"

/* Processes a member string and conditionally replaces another string member before invoking a handler. */
typedef struct TempString TempString;
struct TempString {
    uint8_t allocator; /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint8_t *data;     /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(TempString, allocator) == 0 &&
               offsetof(TempString, data) == 4 &&
               offsetof(TempString, len) == 8 &&
               sizeof(TempString) == 16, "TempString");

/* drawn at twice the size and shrunk, for smooth edges */
GAME_FN(0x561250, THISCALL, uint32_t, TextImage_Draw2x, (uint8_t *self))
{
    TempString tmp1;
    TempString tmp2;
    uint32_t len;
    uint32_t ok;
    uint32_t outRet;
    uint32_t result;
    uint32_t i;
    uint8_t skip;
    uint8_t *src;
    uint8_t *dst;
    uint8_t *p;

    if (*(uint8_t *)(self + 0x60) == 0) {
        return CALL(TextImage_DrawAcross2x, self);
    }

    src = *(uint8_t **)(self + 0x38);
    if (src == 0) {
        src = (uint8_t *)ADDR(String_Empty);
    }

    tmp1.allocator = (uint8_t)ORIG_STACK(uint8_t, 0xb);

    (void)CALL(RefString_Release, &tmp1, 0);

    len = 0;
    while (src[len] != 0) {
        len++;
    }

    ok = CALL(StrBuf_Reserve, &tmp1, len, 1);
    if ((uint8_t)ok != 0) {
        dst = tmp1.data;
        for (i = 0; i < len; i++) {
            dst[i] = src[i];
        }
        tmp1.len = len;
        dst[len] = 0;
    }

    skip = 0;
    if (tmp1.len != 0) {
        p = tmp1.data;
        if (p == 0) {
            p = (uint8_t *)ADDR(String_Empty);
        }
        if (*p == '@') {
            skip = 1;
        }
    }

    if (!skip) {
        outRet = CALL(String_Prepend, &tmp2, 0x40, &tmp1);
        (void)CALL(Str_Assign_544e00, self + 0xc, outRet);

        p = tmp2.data;
        if (p != 0) {
            uint8_t rc = *(p - 1);
            if (rc == 0 || rc == 0xff) {
                (void)CALL(Mem_Free, p - 1);
            } else {
                *(p - 1) = (uint8_t)(rc - 1);
            }
        }
    }

    result = CALL(TextImage_DrawDown2x, self);
    (void)CALL(Str_Assign_544e00, self + 0xc, &tmp1);

    p = tmp1.data;
    if (p != 0) {
        uint8_t rc = *(p - 1);
        if (rc == 0 || rc == 0xff) {
            (void)CALL(Mem_Free, p - 1);
        } else {
            *(p - 1) = (uint8_t)(rc - 1);
        }
    }

    return result;
}
