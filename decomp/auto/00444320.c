#include "../decomp.h"

/* resets a shared-reference link and restores its base vtable */
typedef struct SharedRefNode SharedRefNode;
struct SharedRefNode {
    uint32_t vtable;   /* 0x00 */
    uint32_t obj;      /* 0x04 */
    uint32_t pad08;    /* 0x08 */
    uint32_t pad0c;    /* 0x0c */
    SharedRefNode *next; /* 0x10 */
    SharedRefNode *prev; /* 0x14 */
};
_Static_assert(offsetof(SharedRefNode, vtable) == 0x00 &&
               offsetof(SharedRefNode, obj) == 0x04 &&
               offsetof(SharedRefNode, pad0c) == 0x0c &&
               offsetof(SharedRefNode, next) == 0x10 &&
               offsetof(SharedRefNode, prev) == 0x14, "SharedRefNode");

GAME_FN(0x444320, THISCALL, void, Packet_Destruct, (SharedRefNode *self)) {
    SharedRefNode *next = self->next;
    self->vtable = ADDR(Packet_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            uint32_t prev = (uint32_t)self->prev;
            next->prev = (SharedRefNode *)prev;
            {
                uint32_t savedPrev = (uint32_t)self->prev;
                SharedRefNode *savedNext = self->next;
                *(SharedRefNode **)(savedPrev + 0x10) = savedNext;
            }
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->pad0c = 0;
    self->vtable = ADDR(PacketBase_Vtable);
}
