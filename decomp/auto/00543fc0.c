#include "../types/std.h"

/* Frees every string in the vector, then the vector's array, and with bit 0 of flags the object too */
typedef struct StringArray StringArray;
struct StringArray {
    uint32_t unknown0; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(StringArray, begin) == 4 && offsetof(StringArray, end) == 8 && offsetof(StringArray, cap) == 0xc, "StringArray");

GAME_FN(0x543fc0, THISCALL, uint32_t, StringList_Delete, (StringArray *self, uint32_t flags)) {
    String *item = (String *)(uintptr_t)self->begin;
    String *end = (String *)(uintptr_t)self->end;

    for (; item != end; item++) {
        String_Free(item);
    }

    CALL(Mem_Free, self->begin);
    self->begin = 0;
    self->end = 0;
    self->cap = 0;

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return (uint32_t)self;
}
