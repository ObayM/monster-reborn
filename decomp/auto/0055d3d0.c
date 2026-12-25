#include "../decomp.h"

typedef struct RefNode RefNode;
struct RefNode {
    uint32_t *vtbl;   /* 0x00 */
    uint32_t owner;   /* 0x04 */
    RefNode *next;    /* 0x08 */
    RefNode *prev;    /* 0x0c */
};
_Static_assert(offsetof(RefNode, vtbl) == 0x00 &&
               offsetof(RefNode, owner) == 0x04 &&
               offsetof(RefNode, next) == 0x08 &&
               offsetof(RefNode, prev) == 0x0c, "RefNode");

/* initializes a node and links it into a circular doubly linked list if the target has a next node */
GAME_FN(0x55d3d0, THISCALL, RefNode *, SceneRef_Copy, (RefNode *self, RefNode *other)) {
    self->vtbl = (uint32_t *)ADDR(SceneRef_Vtable);

    if (other->next != NULL) {
        self->next = other;
        self->prev = other->prev;
        ((RefNode *)other->prev)->next = self;
        other->prev = self;
        self->owner = other->owner;
        return self;
    }

    self->next = NULL;
    self->prev = NULL;
    self->owner = other->owner;
    return self;
}
