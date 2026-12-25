#include "../decomp.h"

/* One link in the ring of references to a shared buffer */
typedef struct RingNode {
    uint32_t vtbl;          /* 0x00 */
    void *data;             /* 0x04  the buffer itself */
    uint32_t field_08;      /* 0x08 */
    uint32_t field_0c;      /* 0x0c */
    struct RingNode *next;  /* 0x10 */
    struct RingNode *prev;  /* 0x14 */
} RingNode;
_Static_assert(offsetof(RingNode, data) == 0x04 &&
               offsetof(RingNode, field_0c) == 0x0c &&
               offsetof(RingNode, next) == 0x10 &&
               offsetof(RingNode, prev) == 0x14, "RingNode");

/* Detaches the node from its ring of shared references, frees its buffer and resets it to a plain PacketBase */
GAME_FN(0x543f70, THISCALL, void, SharedBuffer_Destruct, (RingNode *self)) {
    RingNode *next = self->next;

    self->vtbl = ADDR(SharedBuffer_Vtable);
    if (next != 0) {
        if (next == self) {
            CALL(Mem_Free, self->data);
        } else {
            RingNode *prev = self->prev;
            next->prev = prev;
            /* self->next is read again because the store above may land on it */
            prev->next = self->next;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->data = 0;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}
