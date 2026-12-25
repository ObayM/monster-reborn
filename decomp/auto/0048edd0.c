#include "../decomp.h"

/* Looks up a key in a locked tree, inserting it when absent; returns the node and an inserted flag in out[0..1]. */
typedef struct TreeNode TreeNode;
struct TreeNode {
    uint32_t left;       /* 0x00 */
    uint32_t field_04;   /* 0x04 */
    uint32_t right;      /* 0x08 */
    uint32_t key;        /* 0x0c */
};
_Static_assert(offsetof(TreeNode, left) == 0 && offsetof(TreeNode, right) == 8 && offsetof(TreeNode, key) == 0xc, "TreeNode");

typedef struct MapHeader MapHeader;
struct MapHeader {
    uint32_t first;      /* 0x00 */
    uint32_t root;       /* 0x04 */
};
_Static_assert(offsetof(MapHeader, first) == 0 && offsetof(MapHeader, root) == 4, "MapHeader");

typedef struct MapHolder MapHolder;
struct MapHolder {
    uint32_t field_00;   /* 0x00 */
    MapHeader *map;      /* 0x04 */
    uint8_t forceInsert; /* 0x08 */
};
_Static_assert(offsetof(MapHolder, map) == 4 && offsetof(MapHolder, forceInsert) == 8, "MapHolder");

GAME_FN(0x48edd0, THISCALL, uint32_t, Map_FindOrInsert_48edd0, (MapHolder *self, uint32_t *out, uint32_t key))
{
    MapHeader *map = self->map;
    uint8_t went_left = 1;
    uint32_t cur = map->root;
    uint32_t last = (uint32_t)map;
    uint32_t lock, it, flag;

    CALL(CritSec_Enter, &lock);
    uint32_t k = *(volatile uint32_t *)&key;

    while (cur != GAME_VAR(uint32_t, 0x5f3448)) {
        last = cur;
        went_left = (uint8_t)CALL(StringLess_48e4c0, k, cur + 0xc);
        if (went_left != 0)
            cur = ((TreeNode *)cur)->left;
        else
            cur = ((TreeNode *)cur)->right;
    }

    CALL_THIS(AT_sub_5c1ec9, &lock);

    int do_insert = 1;
    if (self->forceInsert == 0) {
        it = last;
        if (went_left == 0 || last != self->map->first) {
            if (went_left != 0)
                CALL(Previous_0x48f9c0, &it);
            do_insert = (uint8_t)CALL(StringLess_48e4c0, it + 0xc, k) != 0;
        }
    }

    uint32_t node;
    if (do_insert) {
        node = *(uint32_t *)CALL(Tree_Insert, self, &key, cur, last, k);
        *(uint8_t *)&flag = 1;
    } else {
        node = it;
        *(uint8_t *)&flag = 0;
    }
    out[0] = node;
    out[1] = flag;
    return (uint32_t)out;
}
