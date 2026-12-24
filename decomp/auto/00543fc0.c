#include "../decomp.h"

/* Frees all elements of a string-pointer array, then frees the array and optionally the container. */
typedef struct StringArray StringArray;
struct StringArray {
    uint32_t unknown0; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(StringArray, begin) == 4 && offsetof(StringArray, end) == 8 && offsetof(StringArray, cap) == 0xc, "StringArray");

GAME_FN(0x543fc0, THISCALL, uint32_t, StringArray_Destroy_543fc0, (StringArray *self, uint32_t flags)) {
    uint32_t p = self->begin;
    uint32_t end = self->end;

    while (p != end) {
        uint32_t str = FIELD(uint32_t, (void *)p, 4);
        if (str != 0) {
            uint8_t *refcount = (uint8_t *)(str - 1);
            if (*refcount == 0 || *refcount == 0xff) {
                CALL_CDECL(0x54a2d0, (uint32_t)refcount);
            } else {
                *refcount = (uint8_t)(*refcount - 1);
            }
        }
        FIELD(uint32_t, (void *)p, 4) = 0;
        FIELD(uint32_t, (void *)p, 8) = 0;
        FIELD(uint32_t, (void *)p, 0xc) = 0;
        p += 0x10;
    }

    CALL_CDECL(0x54a2d0, self->begin);
    self->begin = 0;
    self->end = 0;
    self->cap = 0;

    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }

    return (uint32_t)self;
}
