/* List push and remove */
#include "../decomp.h"

typedef struct ListNode ListNode;

struct ListNode {
    ListNode *next;  /* 0x00 */
    ListNode *prev;  /* 0x04 */
    void *vtbl;      /* 0x08  object embedded here; first field is its vtable pointer */
};
_Static_assert(offsetof(ListNode, next) == 0 && offsetof(ListNode, prev) == 4 &&
               offsetof(ListNode, vtbl) == 8, "ListNode");

typedef struct ListHead ListHead;

struct ListHead {
    uint32_t unknown0;  /* 0x00 */
    ListNode *sentinel; /* 0x04  sentinel node of the circular list */
    int32_t count;      /* 0x08 */
};
_Static_assert(offsetof(ListHead, sentinel) == 4 && offsetof(ListHead, count) == 8, "ListHead");

/* destroys every embedded object in a circular list, frees all nodes plus the sentinel */
GAME_FN(0x4442c0, THISCALL, uint32_t, List_ClearPackets, (ListHead *self)) {
    ListNode *sentinel = self->sentinel;
    ListNode *node = sentinel->next;

    while (node != sentinel) {
        ListNode *next = node->next;
        node->prev->next = next;
        next->prev = node->prev;
        void **vtbl = (void **)node->vtbl;
        CALL_THIS(vtbl[0], &node->vtbl, 0);
        CALL(Mem_Free, node);
        self->count--;
        node = next;
    }

    CALL(Mem_Free, self->sentinel);
    self->sentinel = NULL;
    self->count = 0;
    return 0;
}

/* a list node holding a Packet: the Packet's vtable sits right after the two links */
typedef struct PacketNode PacketNode;

struct PacketNode {
    PacketNode *next; /* 0x00 */
    PacketNode *prev; /* 0x04 */
    void **vtbl;      /* 0x08  vtable of the embedded Packet */
};
_Static_assert(offsetof(PacketNode, next) == 0 && offsetof(PacketNode, prev) == 4 && offsetof(PacketNode, vtbl) == 8, "PacketNode");

/* unlinks a node from its circular list, destroys the embedded Packet, frees the node and counts one packet less */
GAME_FN(0x4443b0, THISCALL, uint32_t, List_ErasePacket, (uint8_t *self, uint32_t *out, PacketNode *node)) {
    PacketNode *next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    CALL_THIS((uint32_t)(*node->vtbl), &node->vtbl, 0);
    CALL(Mem_Free, node);
    FIELD(uint32_t, self, 8) -= 1;
    *out = (uint32_t)next;
    return (uint32_t)out;
}

/* the links of a node in the packet list */
typedef struct PacketListNode PacketListNode;

struct PacketListNode {
    PacketListNode *next; /* 0x00 */
    PacketListNode *prev; /* 0x04 */
};

/* takes the first node off the list and returns it through the out pointer */
GAME_FN(0x4443f0, THISCALL, uint32_t, List_PopHead, (PacketListNode **head, PacketListNode **out, uint32_t unused)) {
    PacketListNode *node = *head;
    *head = node->next;
    *out = node;
    return (uint32_t)out;
}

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
GAME_FN(0x4a4af0, THISCALL, uint32_t, List_DestroyNodes, (ClearList *self)) {
    Node *head = self->head;
    Node *node = head->next;
    while (node != head) {
        Node *next = node->next;
        node->prev->next = next;
        next->prev = node->prev;
        CALL(Mem_Free, node);
        self->count--;
        node = next;
    }
    CALL(Mem_Free, self->head);
    self->head = NULL;
    self->count = 0;
    return 0;
}

/* allocates a 12-byte list node; a NULL link defaults to the node itself, as an empty list's sentinel does */
GAME_FN(0x4a9b90, STDCALL, uint32_t *, List_NewNode, (uint32_t *next, uint32_t prev)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    node[0] = next ? (uint32_t)next : (uint32_t)node;
    node[1] = prev ? prev : (uint32_t)node;
    return node;
}

/* std::list-like push_back: allocates a 12-byte node, links it before the sentinel, stores value, bumps count.
 * The last link goes through the node's own prev field, so an empty list (NULL tail) links the node to itself. */
GAME_FN(0x5493a0, THISCALL, void, List_PushBack, (uint32_t *self, uint32_t value)) {
    uint32_t *sentinel = (uint32_t *)self[1];
    uint32_t *tail = (uint32_t *)sentinel[1];
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    node[0] = sentinel ? (uint32_t)sentinel : (uint32_t)node;
    node[1] = tail ? (uint32_t)tail : (uint32_t)node;
    sentinel[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != NULL) {
        node[2] = value;
    }
    self[2] = self[2] + 1;
}

/* unlink every node of a circular doubly linked list whose value matches, then free it */
typedef struct RemoveAllByValue_ListNode RemoveAllByValue_ListNode;

struct RemoveAllByValue_ListNode {
    RemoveAllByValue_ListNode *next; /* 0x00 */
    RemoveAllByValue_ListNode *prev; /* 0x04 */
    uint32_t value;        /* 0x08 */
};
_Static_assert(offsetof(RemoveAllByValue_ListNode, value) == 8, "ListNode");

GAME_FN(0x5493f0, THISCALL, void, List_RemoveAllByValue, (uint32_t *self, uint32_t value)) {
    RemoveAllByValue_ListNode *sentinel = (RemoveAllByValue_ListNode *)self[1];
    RemoveAllByValue_ListNode *node = sentinel->next;
    if (node == sentinel)
        return;
    do {
        if (node->value == value) {
            RemoveAllByValue_ListNode *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            CALL(Mem_Free, node);
            self[2] = self[2] - 1;
            node = next;
        } else {
            node = node->next;
        }
    } while (node != (RemoveAllByValue_ListNode *)self[1]);
}
