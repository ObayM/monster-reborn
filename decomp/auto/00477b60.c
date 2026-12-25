#include "../decomp.h"

/* initializes a node/list-style object: vtable, key value, and self-linked or null links */
typedef struct Node477b60 Node477b60;
struct Node477b60 {
    uint32_t vtbl;   /* 0x00 */
    uint32_t value;  /* 0x04 */
    Node477b60 *next;/* 0x08 */
    Node477b60 *prev;/* 0x0c */
};
_Static_assert(offsetof(Node477b60, vtbl) == 0 && offsetof(Node477b60, value) == 4 &&
               offsetof(Node477b60, next) == 8 && offsetof(Node477b60, prev) == 0xc, "Node477b60");

GAME_FN(0x477b60, THISCALL, uint32_t, SharedRef_ConstructString, (Node477b60 *self, uint32_t value, uint8_t linked)) {
    self->value = value;
    self->vtbl = ADDR(SharedRef_StringVtable);
    if (linked != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return (uint32_t)self;
}
