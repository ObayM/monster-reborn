#include "../decomp.h"

/* clone an 8-byte-element list into a freshly allocated buffer, consuming the source entries */
typedef struct CopyEntry CopyEntry;
struct CopyEntry {
    uint8_t flag;    /* 0x00 */
    uint8_t pad[3];  /* 0x01 */
    uint32_t value;  /* 0x04 */
};
_Static_assert(sizeof(CopyEntry) == 8 && offsetof(CopyEntry, value) == 4, "CopyEntry");

typedef struct CopyList CopyList;
struct CopyList {
    uint8_t flag;       /* 0x00 */
    CopyEntry *begin;   /* 0x04 */
    CopyEntry *end;     /* 0x08 */
    CopyEntry *cap;     /* 0x0c */
};
_Static_assert(offsetof(CopyList, begin) == 4 && offsetof(CopyList, end) == 8 &&
               offsetof(CopyList, cap) == 0xc, "CopyList");

/* Copies the list of cards, taking ownership from the source. */
GAME_FN(0x462f00, THISCALL, CopyList *, UndoStep_MoveCards, (CopyList *self, CopyList *source)) {
    self->flag = source->flag;

    int32_t count;
    if (source->begin == NULL) {
        count = 0;
    } else {
        int32_t diff = (int32_t)((uint32_t)source->end - (uint32_t)source->begin);
        count = diff >> 3;
    }
    if (count < 0) {
        count = 0;
    }

    uint32_t size = (uint32_t)count * 8u;
    uintptr_t dest = (uintptr_t)CALL(Mem_Alloc, size);
    self->begin = (CopyEntry *)dest;

    uintptr_t src_entry = (uintptr_t)source->begin;
    uintptr_t src_end = (uintptr_t)source->end;
    while (src_entry != src_end) {
        if (dest != 0) {
            uint8_t flag = *(uint8_t *)src_entry;
            *(uint8_t *)dest = flag;
            uint32_t value = *(uint32_t *)(src_entry + 4);
            *(uint8_t *)src_entry = 0;
            *(uint32_t *)(dest + 4) = value;
        }
        src_entry += 8;
        dest += 8;
    }

    self->end = (CopyEntry *)dest;
    self->cap = (CopyEntry *)dest;
    return self;
}
