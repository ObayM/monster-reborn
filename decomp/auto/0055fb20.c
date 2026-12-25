#include "../decomp.h"

/* node of the map's red-black tree: left, parent, right at 0/4/8 */
typedef struct MapNode {
    struct MapNode *left;       /* 0x00 */
    struct MapNode *parent;     /* 0x04 */
    struct MapNode *right;      /* 0x08 */
} MapNode;

/* std::map/set iterator operator++ (in-order successor) */
GAME_FN(0x55fb20, THISCALL, uint32_t, SoundSetIterator_Increment, (MapNode **it)) {
    uint32_t guard, inner_guard;
    CALL(CritSec_Enter, &guard);
    MapNode *node = *it;
    MapNode *nil = (MapNode *)Sound_SetNil;
    MapNode *right = node->right;
    if (right == nil) {
        MapNode *parent = node->parent;
        if (*it == parent->right) {
            do {
                *it = parent;
                parent = parent->parent;
            } while (*it == parent->right);
        }
        if ((*it)->right != parent) {
            *it = parent;
        }
    } else {
        CALL(CritSec_Enter, &inner_guard);
        nil = (MapNode *)Sound_SetNil;
        MapNode *walk = right;
        MapNode *child = walk->left;
        while (child != nil) {
            walk = child;
            child = walk->left;
        }
        CALL_THIS(AT_CritSec_Leave, &inner_guard);
        *it = walk;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
