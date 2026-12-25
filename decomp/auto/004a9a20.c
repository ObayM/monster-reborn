#include "../decomp.h"

/* destroys/resets a shared-reference node: unlinks from circular list and resets vtable/fields */
typedef struct SharedRefNode SharedRefNode;
struct SharedRefNode {
    uint32_t vtbl;       /* 0x00 */
    uint32_t obj;        /* 0x04 */
    uint32_t field_08;   /* 0x08 */
    uint32_t field_0c;   /* 0x0c */
    SharedRefNode *next; /* 0x10 */
    SharedRefNode *prev; /* 0x14 */
};
_Static_assert(offsetof(SharedRefNode, vtbl) == 0x00 &&
               offsetof(SharedRefNode, obj) == 0x04 &&
               offsetof(SharedRefNode, field_0c) == 0x0c &&
               offsetof(SharedRefNode, next) == 0x10 &&
               offsetof(SharedRefNode, prev) == 0x14, "SharedRefNode");

GAME_FN(0x4a9a20, THISCALL, void, RectArray_Destruct, (SharedRefNode *self)) {
    self->vtbl = ADDR(RectArray_Vtable);
    if (self->next != 0) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->obj = 0;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}
