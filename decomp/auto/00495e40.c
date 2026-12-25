#include "../pixels.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases one by one */

typedef struct ComMap_Node ComMap_Node;

/* the tree's header node, the container keeps a pointer to it and ends the range with it */
typedef struct ComMap_Head {
    ComMap_Node *first;
    ComMap_Node *root;
    ComMap_Node *last;
} ComMap_Head;

struct ComMap_Node {
    ComMap_Node *next;
    uint32_t unused04;
    uint32_t value;
};

typedef struct ComMap {
    uint32_t vtbl;
    ComMap_Head *head;
    uint32_t unused08;
    uint32_t size;
} ComMap;

GAME_FN(0x495e40, THISCALL, uint32_t *, ComMap_EraseRange, (ComMap *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint8_t lock[4];
    uint8_t tree_lock[4];
    uint32_t tmp[2];

    if (self->size != 0 && first == (uint32_t)self->head->first && last == (uint32_t)self->head) {
        CALL(CritSec_Enter, lock);
        ComMap_Node *node = self->head->root;
        CALL(CritSec_Enter, tree_lock);
        while (node != (ComMap_Node *)ComMap_Nil) {
            CALL(ComMap_DestroyNodes, self, node->value);
            ComMap_Node *next = node->next;
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, tree_lock);
        self->head->root = (ComMap_Node *)ComMap_Nil;
        self->size = 0;
        self->head->first = (ComMap_Node *)self->head;
        self->head->last = (ComMap_Node *)self->head;
        *out = (uint32_t)self->head->first;
        CALL_THIS(AT_CritSec_Leave, lock);
        return out;
    }

    while (first != last) {
        uint32_t node = first;
        CALL(ComMap_NextNode, &first);
        CALL(ComMap_Erase, self, tmp, node);
    }
    *out = first;
    return out;
}
