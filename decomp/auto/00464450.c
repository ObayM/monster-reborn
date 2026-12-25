#include "../decomp.h"

/* constructor-like setup that installs two vtables and releases the shared subobject at offset 0x10 */
typedef struct Node Node;
struct Node {
    uint32_t vtbl;      /* 0x00 */
    uint8_t pad04[0x0c];
    uint32_t vtbl2;     /* 0x10 */
    uint32_t obj;       /* 0x14 */
    uint32_t next;      /* 0x18 */
    uint32_t prev;      /* 0x1c */
    uint8_t pad20[0x28];
    uint32_t field48;   /* 0x48 */
};
_Static_assert(offsetof(Node, vtbl) == 0x00 &&
               offsetof(Node, vtbl2) == 0x10 &&
               offsetof(Node, obj) == 0x14 &&
               offsetof(Node, next) == 0x18 &&
               offsetof(Node, prev) == 0x1c &&
               offsetof(Node, field48) == 0x48, "Node464450");

GAME_FN(0x464450, THISCALL, uint32_t, NewBadge_Destruct, (Node *self)) {
    self->vtbl = STR(0x5db810, "0DF");
    CALL(Surface_Destruct, (uint32_t *)((uint8_t *)self + 0x48));
    self->vtbl2 = STR(0x5db7e4, "0}G");

    uint32_t n = self->next;
    if (n != 0) {
        if (n == (uint32_t)(uintptr_t)&self->vtbl2) {
            uint32_t obj = self->obj;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                uint32_t fn = *(uint32_t *)(uintptr_t)vtbl;
                CALL_THIS(fn, (void *)(uintptr_t)obj, 1);
            }
        } else {
            uint32_t ecx = self->prev;
            FIELD(uint32_t, (void *)(uintptr_t)n, 0xc) = ecx;
            uint32_t edx = self->prev;
            uint32_t eax = self->next;
            FIELD(uint32_t, (void *)(uintptr_t)edx, 0x8) = eax;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->obj = 0;
    self->vtbl2 = ADDR(SharedRef_BaseVtable);
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
