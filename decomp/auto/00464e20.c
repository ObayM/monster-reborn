#include "../decomp.h"

typedef struct TmpList TmpList;
struct TmpList {
    uint32_t vtbl;      /* 0x00 */
    uint32_t *node;     /* 0x04 */
    TmpList *next;      /* 0x08 */
    TmpList *prev;      /* 0x0c */
};
_Static_assert(offsetof(TmpList, vtbl) == 0 && offsetof(TmpList, node) == 4 &&
               offsetof(TmpList, next) == 8 && offsetof(TmpList, prev) == 0xc, "TmpList");

/* builds two single-node temp lists holding (card,count,-1) and inserts them into the shown list and the backing list of a row */
GAME_FN(0x464e20, THISCALL, void, DeckTable_AppendTrunkEntry, (uint8_t *self, uint32_t row, uint32_t card, uint32_t count)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    TmpList *shown_ref = (TmpList *)(frame + 0x24);
    TmpList *all_ref = (TmpList *)(frame + 0x14);
    TmpList *next;
    uint32_t *entry;
    uint8_t *vector;

    entry = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (entry) {
        entry[0] = card;
        entry[1] = count;
        entry[2] = 0xffffffffu;
    }
    vector = self + (row + 0xbu) * 0x10u;
    shown_ref->node = NULL;
    shown_ref->prev = NULL;
    shown_ref->next = NULL;
    shown_ref->vtbl = ADDR(ArrayRef_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ArrayRef_Vtable) + 0x4), shown_ref);
    if (entry) {
        shown_ref->node = entry;
        shown_ref->prev = shown_ref;
        shown_ref->next = shown_ref;
    }
    CALL(Vector_InsertArrayRef, vector, FIELD(uint32_t, vector, 8), shown_ref);
    shown_ref->vtbl = ADDR(ArrayRef_Vtable);
    CALL(SurfaceFactoryRef_Release, shown_ref);

    entry = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (entry) {
        entry[0] = card;
        entry[1] = count;
        entry[2] = 0xffffffffu;
    }
    vector = self + (row + 7u) * 0x10u;
    all_ref->node = NULL;
    all_ref->vtbl = ADDR(ArrayRef_Vtable);
    all_ref->prev = NULL;
    all_ref->next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ArrayRef_Vtable) + 0x4), all_ref);
    if (entry) {
        all_ref->node = entry;
        all_ref->prev = all_ref;
        all_ref->next = all_ref;
    }
    CALL(Vector8_InsertCopies, vector, FIELD(uint32_t, vector, 8), 1, all_ref);
    next = all_ref->next;
    all_ref->vtbl = ADDR(ArrayRef_Vtable);
    if (next) {
        if (next == all_ref) {
            CALL(Mem_Free, all_ref->node);
            return;
        }
        next->prev = all_ref->prev;
        all_ref->prev->next = next;
    }
}
