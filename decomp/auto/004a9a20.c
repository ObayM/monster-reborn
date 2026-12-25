#include "../decomp.h"

/* a node sharing its obj with copies on a ring: when it is alone the buffer goes away */
typedef struct RectArrayNode RectArrayNode;
struct RectArrayNode {
    uint32_t vtbl;       /* 0x00 */
    void *obj;           /* 0x04 */
    uint32_t field_08;   /* 0x08 */
    uint32_t field_0c;   /* 0x0c */
    RectArrayNode *next; /* 0x10 */
    RectArrayNode *prev; /* 0x14 */
};
_Static_assert(offsetof(RectArrayNode, next) == 0x10 &&
               offsetof(RectArrayNode, prev) == 0x14, "RectArrayNode");

GAME_FN(0x4a9a20, THISCALL, void, RectArray_Destruct, (RectArrayNode *self)) {
    self->vtbl = ADDR(RectArray_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}
