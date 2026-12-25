#include "../decomp.h"

/* inserts a node into an owner's circular doubly-linked list, or initializes it standalone */
typedef struct Node Node;
struct Node {
    uint32_t vtbl;     /* 0x00 */
    uint32_t field4;   /* 0x04 */
    Node *next;        /* 0x08 */
    Node *prev;        /* 0x0c */
    uint32_t field10;  /* 0x10 */
};
_Static_assert(offsetof(Node, vtbl) == 0 && offsetof(Node, field4) == 4 &&
               offsetof(Node, next) == 8 && offsetof(Node, prev) == 0xc &&
               offsetof(Node, field10) == 0x10, "Node");

GAME_FN(0x55d360, THISCALL, void, SceneEntry_CopyConstruct, (Node *self, Node *owner)) {
    self->vtbl = ADDR(SceneRef_Vtable);
    if (owner->next != NULL) {
        uint32_t t;
        self->next = owner;
        self->prev = owner->prev;
        owner->prev->next = self;
        t = owner->field4;
        owner->prev = self;
        self->field4 = t;
        self->field10 = owner->field10;
    } else {
        self->next = NULL;
        self->prev = NULL;
        self->field4 = owner->field4;
        self->field10 = owner->field10;
    }
}
