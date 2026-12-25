#include "../decomp.h"

/* tears down several subobjects and releases a shared reference */
typedef struct SharedRef448870 SharedRef448870;
struct SharedRef448870 {
    uint32_t vtbl; /* 0x00 */
    uint8_t *obj; /* 0x04 */
    SharedRef448870 *next; /* 0x08 */
    SharedRef448870 *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef448870, vtbl) == 0x00 &&
               offsetof(SharedRef448870, obj) == 0x04 &&
               offsetof(SharedRef448870, next) == 0x08 &&
               offsetof(SharedRef448870, prev) == 0x0c, "SharedRef448870");

GAME_FN(0x448870, THISCALL, void, ScrollBar_DestructBase, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0xe4);
    if (p != 0) {
        uint8_t *pc = (uint8_t *)(uintptr_t)p - 1;
        uint8_t c = *pc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, pc);
        } else {
            *pc = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    FIELD(uint32_t, self, 0x64) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (void *)(self + 0x64), 0x7fffffff);

    uint32_t last = FIELD(uint32_t, self, 0xc8);
    uint32_t first = FIELD(uint32_t, self, 0xc4);
    CALL(OwnVec_Erase, (void *)(self + 0xc0), first, last);
    CALL(OwnVec_Clear, (void *)(self + 0xc0));
    CALL(AssetList_Destruct, (void *)(self + 0x64));

    FIELD(uint32_t, self, 0) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 4) = ADDR(SharedRef_MouseVtable);

    SharedRef448870 *shared = (SharedRef448870 *)(self + 4);
    SharedRef448870 *next = shared->next;
    if (next != NULL) {
        if (next == shared) {
            if (shared->obj != NULL) {
                uint32_t *vtable = *(uint32_t **)shared->obj;
                CALL_THIS(vtable[9], (void *)shared->obj, 1);
            }
        } else {
            SharedRef448870 *prev = shared->prev;
            next->prev = prev;
            prev = shared->prev;
            next = shared->next;
            prev->next = next;
        }
        shared->prev = NULL;
        shared->next = NULL;
    }
    shared->obj = NULL;
    shared->vtbl = ADDR(SharedRef_BaseVtable);
}
