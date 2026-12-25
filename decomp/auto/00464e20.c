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

/* builds two single-node temp lists holding (a,b,-1) and passes them to calls on two sub-objects of this */
GAME_FN(0x464e20, THISCALL, void, DeckTable_AppendTrunkEntry, (uint8_t *self, uint32_t idx, uint32_t a, uint32_t b)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    TmpList *l1 = (TmpList *)(frame + 0x24);
    TmpList *l2 = (TmpList *)(frame + 0x14);
    TmpList *next;
    uint32_t *n;
    uint8_t *obj;

    n = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (n) {
        n[0] = a;
        n[1] = b;
        n[2] = 0xffffffffu;
    }
    obj = self + (idx + 0xbu) * 0x10u;
    l1->node = NULL;
    l1->prev = NULL;
    l1->next = NULL;
    l1->vtbl = ADDR(SharedRef_ArrayVtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5db834), l1);
    if (n) {
        l1->node = n;
        l1->prev = l1;
        l1->next = l1;
    }
    CALL(Vector_InsertArrayRef, obj, FIELD(uint32_t, obj, 8), l1);
    l1->vtbl = ADDR(SharedRef_ArrayVtable);
    CALL(SurfaceFactoryRef_Release, l1);

    n = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (n) {
        n[0] = a;
        n[1] = b;
        n[2] = 0xffffffffu;
    }
    obj = self + (idx + 7u) * 0x10u;
    l2->node = NULL;
    l2->vtbl = ADDR(SharedRef_ArrayVtable);
    l2->prev = NULL;
    l2->next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, 0x5db834), l2);
    if (n) {
        l2->node = n;
        l2->prev = l2;
        l2->next = l2;
    }
    CALL(Vector8_InsertCopies, obj, FIELD(uint32_t, obj, 8), 1, l2);
    next = l2->next;
    l2->vtbl = ADDR(SharedRef_ArrayVtable);
    if (next) {
        if (next == l2) {
            CALL(Mem_Free, l2->node);
            return;
        }
        next->prev = l2->prev;
        l2->prev->next = next;
    }
}
