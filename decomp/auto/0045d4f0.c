#include "../decomp.h"

typedef struct Node_45d4f0 { struct Node_45d4f0 *left, *parent, *right; uint32_t key; } Node_45d4f0;
typedef struct { Node_45d4f0 *node; uint32_t added; } Place_45d4f0;
typedef struct { uint32_t unused; Node_45d4f0 *head; uint8_t allow_twins; } Set_45d4f0;

/* std::set::insert: finds the leaf where the key belongs, answers the node that has it now and whether it's new */
GAME_FN(0x45d4f0, THISCALL, Place_45d4f0 *, ObjectSet_Insert, (Set_45d4f0 *self, Place_45d4f0 *out, const uint32_t *key)) {
    Node_45d4f0 *above = self->head, *at = above->parent, *nothing;
    uint32_t lock, node;
    int smaller = 1;
    CALL(CritSec_Enter, &lock);
    nothing = GAME_VAR(Node_45d4f0 *, ADDR(ObjectSet_Nil));
    while (at != nothing) {
        above = at;
        smaller = *key < at->key;
        at = smaller ? at->left : at->right;
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (!self->allow_twins) {
        Node_45d4f0 *before = above;
        int first = 0;
        if (smaller) {
            if (above == self->head->left) first = 1;
            else CALL(ObjectSet_PrevNode, &before);
        }
        if (!first && before->key >= *key) {
            out->node = before;
            out->added = 0;
            return out;
        }
    }
    out->node = *(Node_45d4f0 **)CALL(ObjectSet_InsertNode, self, &node, at, above, key);
    out->added = 1;
    return out;
}
