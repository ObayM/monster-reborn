#include "../decomp.h"

typedef struct Node4443b0 Node4443b0;
struct Node4443b0 {
    Node4443b0 *next; /* 0x00 */
    Node4443b0 *prev; /* 0x04 */
    void **vtbl;      /* 0x08  vptr of embedded object */
};
_Static_assert(offsetof(Node4443b0, next) == 0 && offsetof(Node4443b0, prev) == 4 && offsetof(Node4443b0, vtbl) == 8, "Node4443b0");

/* unlinks a node from its circular list, destroys its embedded object, frees the node and returns its old successor via out */
GAME_FN(0x4443b0, THISCALL, uint32_t, sub_4443b0, (uint8_t *self, uint32_t *out, Node4443b0 *node)) {
    Node4443b0 *next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    CALL_THIS((uint32_t)(*node->vtbl), &node->vtbl, 0);
    CALL_CDECL(0x54a2d0, node);
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 8) - 1;
    *out = (uint32_t)next;
    return (uint32_t)out;
}
