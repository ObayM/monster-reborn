#include "../decomp.h"

/* creates a node with a fixed vtable and links it into the container's existing chain */
typedef struct Node494f50 Node494f50;
struct Node494f50 {
    uint32_t vtbl;          /* 0x00 */
    uint32_t link;          /* 0x04 */
    Node494f50 *prev;       /* 0x08 */
    Node494f50 *next;       /* 0x0c */
};
_Static_assert(offsetof(Node494f50, vtbl) == 0x00 &&
               offsetof(Node494f50, link) == 0x04 &&
               offsetof(Node494f50, prev) == 0x08 &&
               offsetof(Node494f50, next) == 0x0c, "Node494f50");

typedef struct Container494f50 Container494f50;
struct Container494f50 {
    uint8_t pad0[0xc];      /* 0x00 */
    Node494f50 root;        /* 0x0c */
};
_Static_assert(offsetof(Container494f50, root) == 0x0c, "Container494f50");

GAME_FN(0x494f50, THISCALL, Node494f50 *, MusicPlayer_GetFactory, (Container494f50 *self, Node494f50 *node)) {
    Node494f50 *root = &self->root;

    node->vtbl = ADDR(SharedRef_AudioFactoryVtable);
    if (root->prev != 0) {
        node->prev = root;
        node->next = root->next;
        root->next->prev = node;
        root->next = node;
        node->link = root->link;
    } else {
        node->prev = 0;
        node->next = 0;
        node->link = root->link;
    }
    return node;
}
