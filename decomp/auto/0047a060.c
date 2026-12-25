#include "../decomp.h"

/* maps bytes 0xC0-0xFF in a reference-counted string through a 64-entry table */
typedef struct StringLike {
    uint32_t alloc; /* 0x00 */
    uint32_t buf;   /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} StringLike;
_Static_assert(offsetof(StringLike, buf) == 4 && offsetof(StringLike, len) == 8 && offsetof(StringLike, cap) == 0xc, "StringLike");

static uint32_t String_GetElemPtr_47a060(StringLike *s, uint32_t i, uint32_t len) {
    if (len < i || s->buf == 0) {
        return ADDR(String_Empty);
    }

    uint8_t ref = *(uint8_t *)(s->buf - 1);
    if (ref != 0 && ref != 0xff) {
        uint32_t v = CALL_THIS(AT_String_MaxSize, s);
        if (v < len) {
            CALL(String_ThrowLengthError);
        }

        uint32_t cur = s->buf;
        if (cur != 0) {
            uint8_t r2 = *(uint8_t *)(cur - 1);
            if (r2 != 0 && r2 != 0xff) {
                if (len == 0) {
                    *(uint8_t *)(cur - 1) = (uint8_t)(r2 - 1);
                    CALL(String_Tidy, s, 0);
                } else {
                    CALL(String_Grow, s, len);
                }
            } else {
                if (len == 0) {
                    CALL(String_SetLength, s, 0);
                } else if (s->cap < len) {
                    CALL(String_Grow, s, len);
                }
            }
        } else {
            if (len != 0 && s->cap < len) {
                CALL(String_Grow, s, len);
            }
        }
    }

    if (s->buf != 0) {
        *(uint8_t *)(s->buf - 1) = 0xff;
    }
    return s->buf + i;
}

GAME_FN(0x47a060, CDECLCALL, uint32_t, String_StripAccents, (StringLike *self)) {
    uint16_t table[64] = {
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x43,
        0x45, 0x45, 0x45, 0x45, 0x49, 0x49, 0x49, 0x49,
        0x44, 0x4e, 0x4f, 0x4f, 0x4f, 0x4f, 0x4f, 0x00,
        0x00, 0x55, 0x55, 0x55, 0x55, 0x59, 0x50, 0x53,
        0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x63,
        0x65, 0x65, 0x65, 0x65, 0x69, 0x69, 0x69, 0x69,
        0x64, 0x6e, 0x6f, 0x6f, 0x6f, 0x6f, 0x6f, 0x00,
        0x00, 0x75, 0x75, 0x75, 0x75, 0x79, 0x70, 0x79
    };

    uint32_t i = 0;
    uint32_t len = self->len;
    uint32_t ret_eax = 0x79;
    uint32_t p, p2;
    uint8_t c, mapped;

    if ((int32_t)len <= 0) {
        return ret_eax;
    }

    do {
        p = String_GetElemPtr_47a060(self, i, len);
        c = *(uint8_t *)p;
        ret_eax = (p & 0xffffff00u) | (uint32_t)c;

        if (c >= 0xc0) {
            len = self->len;
            p2 = String_GetElemPtr_47a060(self, i, len);
            mapped = (uint8_t)table[c - 0xc0];
            *(uint8_t *)p2 = mapped;
            ret_eax = p2;
        }

        len = self->len;
        i++;
    } while ((int32_t)len > (int32_t)i);

    return ret_eax;
}
