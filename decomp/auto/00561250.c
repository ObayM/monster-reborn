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
    TempString face;
    TempString atFace;
    uint32_t length;
    uint32_t reserved;
    uint32_t prepended;
    uint32_t drawn;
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

    face.allocator = (uint8_t)ORIG_STACK(uint8_t, 0xb);

    (void)CALL(String_Tidy, &face, 0);

    length = 0;
    while (src[length] != 0) {
        length++;
    }

    reserved = CALL(String_Reserve, &face, length, 1);
    if ((uint8_t)reserved != 0) {
        dst = face.data;
        for (i = 0; i < length; i++) {
            dst[i] = src[i];
        }
        face.len = length;
        dst[length] = 0;
    }

    skip = 0;
    if (face.len != 0) {
        p = face.data;
        if (p == 0) {
            p = (uint8_t *)ADDR(String_Empty);
        }
        if (*p == '@') {
            skip = 1;
        }
    }

    if (!skip) {
        prepended = CALL(String_Prepend, &atFace, 0x40, &face);
        (void)CALL(Font_SetFace, self + 0xc, prepended);

        p = atFace.data;
        if (p != 0) {
            uint8_t rc = *(p - 1);
            if (rc == 0 || rc == 0xff) {
                (void)CALL(Mem_Free, p - 1);
            } else {
                *(p - 1) = (uint8_t)(rc - 1);
            }
        }
    }

    drawn = CALL(TextImage_DrawDown2x, self);
    (void)CALL(Font_SetFace, self + 0xc, &face);

    p = face.data;
    if (p != 0) {
        uint8_t rc = *(p - 1);
        if (rc == 0 || rc == 0xff) {
            (void)CALL(Mem_Free, p - 1);
        } else {
            *(p - 1) = (uint8_t)(rc - 1);
        }
    }

    return drawn;
}
