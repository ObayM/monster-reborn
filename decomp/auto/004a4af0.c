#include "../decomp.h"

typedef struct Node Node;
struct Node {
    Node *next; /* 0x00 */
    Node *prev; /* 0x04 */
};
_Static_assert(offsetof(Node, next) == 0 && offsetof(Node, prev) == 4, "Node");

typedef struct ClearList ClearList;
struct ClearList {
    uint32_t unknown0; /* 0x00 */
    Node *head;        /* 0x04  sentinel node of circular doubly-linked list */
    int32_t count;     /* 0x08 */
};
_Static_assert(offsetof(ClearList, head) == 4 && offsetof(ClearList, count) == 8, "ClearList");

/* frees every node in the circular list, then the sentinel, and resets head/count */
GAME_FN(0x4a4af0, THISCALL, uint32_t, ClearList_Clear_4a4af0, (ClearList *self)) {
    Node *head = self->head;
    Node *node = head->next;
    while (node != head) {
        Node *next = node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        CALL_CDECL(0x54a2d0, node);
        self->count = self->count - 1;
        node = next;
    }
    CALL_CDECL(0x54a2d0, self->head);
    self->head = NULL;
    self->count = 0;
    return 0;
}
