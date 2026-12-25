#include "../decomp.h"

/* Decodes/encodes the source buffer into a newly allocated block unless it is already valid */
typedef struct EncodedOwner EncodedOwner;
struct EncodedOwner {
    uint32_t *vtable;       /* 0x00 */
    uint32_t pad04;         /* 0x04 */
    uint8_t *src;           /* 0x08 */
    uint32_t len;           /* 0x0c */
    uint32_t *buf;          /* 0x10 */
    uint8_t pad14[0x10];    /* 0x14 */
    uint8_t flag;           /* 0x24 */
};
_Static_assert(offsetof(EncodedOwner, src) == 0x08 &&
               offsetof(EncodedOwner, len) == 0x0c &&
               offsetof(EncodedOwner, buf) == 0x10 &&
               offsetof(EncodedOwner, flag) == 0x24, "EncodedOwner");

/* Wraps the data in the scrambled YPK1 form. */
GAME_FN(0x542230, THISCALL, uint32_t, GameFile_Encode, (EncodedOwner *self)) {
    if (*self->buf == 0x314b5059u)
        return 1;
    if (self->flag != 0)
        return 1;

    uint32_t len = self->len;
    uint32_t total = len + 4u;
    uint32_t *raw = (uint32_t *)WIN32(GlobalAlloc, 0x10, total + 1u);
    uint8_t *bytes = (uint8_t *)raw;

    bytes[total] = 0;

    for (uint32_t i = 0; i < len; i++) {
        uint8_t c = self->src[i];
        uint8_t swapped = (uint8_t)(((c & 0x0fu) << 4) + (c >> 4));
        bytes[i + 4u] = swapped ^ 0xccu;
    }

    *raw = 0x314b5059u;

    CALL_THIS(self->vtable[3], self);

    self->src = bytes;
    self->buf = raw;
    self->len = total;
    self->flag = 0;

    return 0;
}
