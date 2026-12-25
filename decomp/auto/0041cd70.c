#include "../decomp.h"

/* vector of {char flag; Obj *ptr} 8-byte entries: delete owned objects, free buffer, reset */
typedef struct VecEntry {
    uint8_t flag;       /* 0x00 */
    uint8_t pad[3];
    void **obj;         /* 0x04 */
} VecEntry;

typedef struct OwnVec {
    uint32_t unk0;      /* 0x00 */
    VecEntry *begin;    /* 0x04 */
    VecEntry *end;      /* 0x08 */
    uint32_t cap;       /* 0x0c */
} OwnVec;
_Static_assert(offsetof(OwnVec, begin) == 4 && offsetof(OwnVec, end) == 8 && offsetof(OwnVec, cap) == 0xc, "OwnVec");
_Static_assert(offsetof(VecEntry, obj) == 4, "VecEntry");

GAME_FN(0x41cd70, THISCALL, void, OwnVec_Clear, (OwnVec *self)) {
    VecEntry *end = self->end;
    for (VecEntry *entry = self->begin; entry != end; entry++) {
        if (entry->flag != 0 && entry->obj != NULL) {
            CALL_THIS(((uint32_t *)*entry->obj)[0], entry->obj, 1);
        }
    }
    CALL(Mem_Free, self->begin);
    self->begin = NULL;
    self->end = NULL;
    self->cap = 0;
}
