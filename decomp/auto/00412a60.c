#include "../decomp.h"

/* node of the map's red-black tree: the nil sentinel is shared, DwordMap_Nil points to it */
typedef struct MapNode MapNode;
struct MapNode { MapNode *left, *parent, *right; };

#define MAP_NIL ((MapNode *)DwordMap_Nil)

/* tree iterator operator++ (in-order successor), with a lock object held on the stack */
GAME_FN(0x412a60, THISCALL, uint32_t, DwordMap_Next, (MapNode **self)) {
    uint32_t outer_lock, inner_lock;
    MapNode *node, *parent;

    CALL(CritSec_Enter, &outer_lock);
    node = (*self)->right;
    if (node != MAP_NIL) {
        CALL(CritSec_Enter, &inner_lock);
        while (node->left != MAP_NIL)
            node = node->left;
        CALL_THIS(AT_CritSec_Leave, &inner_lock);
        *self = node;
    } else {
        parent = (*self)->parent;
        if (*self == parent->right) {
            do {
                *self = parent;
                parent = parent->parent;
            } while (*self == parent->right);
        }
        if ((*self)->right != parent)
            *self = parent;
    }
    return CALL_THIS(AT_CritSec_Leave, &outer_lock);
}
