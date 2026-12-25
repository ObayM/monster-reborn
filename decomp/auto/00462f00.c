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
GAME_FN(0x462f00, THISCALL, CopyList *, UndoStep_MoveCards, (CopyList *self, CopyList *src)) {
    int32_t count;
    uint32_t size;
    uintptr_t sp, ep, dp;

    self->flag = src->flag;
    if (src->begin == NULL) {
        count = 0;
    } else {
        int32_t diff = (int32_t)((uint32_t)src->end - (uint32_t)src->begin);
        count = diff >> 3;
    }
    if (count < 0) {
        count = 0;
    }
    size = (uint32_t)count * 8u;
    dp = (uintptr_t)CALL(Mem_Alloc, size);
    self->begin = (CopyEntry *)dp;
    ep = (uintptr_t)src->end;
    sp = (uintptr_t)src->begin;
    while (sp != ep) {
        if (dp != 0) {
            uint8_t f = *(uint8_t *)sp;
            *(uint8_t *)dp = f;
            uint32_t v = *(uint32_t *)(sp + 4);
            *(uint8_t *)sp = 0;
            *(uint32_t *)(dp + 4) = v;
        }
        sp += 8;
        dp += 8;
    }
    self->end = (CopyEntry *)dp;
    self->cap = (CopyEntry *)dp;
    return self;
}
