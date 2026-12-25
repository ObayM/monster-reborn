#include "../decomp.h"

/* tree lookup/insertion returning a node and an insertion flag into out[0..1] */
typedef struct TreeNode TreeNode;
struct TreeNode {
    uint32_t left;   /* 0x00 */
    uint32_t parent; /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t key;    /* 0x0c */
};
_Static_assert(offsetof(TreeNode, left) == 0 && offsetof(TreeNode, right) == 8 &&
               offsetof(TreeNode, key) == 0xc, "TreeNode");

typedef struct MapHeader MapHeader;
struct MapHeader {
    uint32_t minNode; /* 0x00 */
    uint32_t root;    /* 0x04 */
};
_Static_assert(offsetof(MapHeader, minNode) == 0 && offsetof(MapHeader, root) == 4, "MapHeader");

typedef struct Map Map;
struct Map {
    uint32_t unknown0; /* 0x00 */
    uint32_t header;   /* 0x04 */
    uint8_t flag;      /* 0x08 */
};
_Static_assert(offsetof(Map, header) == 4 && offsetof(Map, flag) == 8, "Map");

GAME_FN(0x4ac3a0, THISCALL, uint32_t *, SurfaceSet_Insert,
        (Map *self, uint32_t *out, uint32_t *key))
{
    uint32_t lockObj = ORIG_STACK(uint32_t, 0x14);
    uint32_t headerAddr = self->header;
    uint32_t candidate = headerAddr;
    uint32_t terminal = ((MapHeader *)headerAddr)->root;
    uint32_t keySlot = (uint32_t)key;
    uint32_t keyVal = 0;
    uint8_t less = 1;
    uint32_t sentinel;

    (void)CALL(CritSec_Enter, (uint32_t)&lockObj);

    sentinel = Surface_RegistryNil;
    if (terminal != sentinel) {
        keyVal = *(uint32_t *)key;
        do {
            uint32_t nodeKey = ((TreeNode *)terminal)->key;
            candidate = terminal;
            less = (uint8_t)(keyVal < nodeKey);
            if (less) {
                terminal = ((TreeNode *)terminal)->left;
            } else {
                terminal = ((TreeNode *)terminal)->right;
            }
        } while (terminal != sentinel);
    }

    (void)CALL_THIS(AT_CritSec_Leave, (uint32_t)&lockObj);

    if (self->flag != 0) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self,
                               (uint32_t)&keySlot, terminal, candidate, (uint32_t)key);
        uint32_t nodeVal = *(uint32_t *)r;
        out[0] = nodeVal;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t cur = candidate;
    uint32_t nodeSlot = cur;
    if (less) {
        if (candidate == ((MapHeader *)self->header)->minNode) {
            uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self,
                                   (uint32_t)&keySlot, terminal, candidate, (uint32_t)key);
            uint32_t nodeVal = *(uint32_t *)r;
            uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
            out[0] = nodeVal;
            out[1] = flag;
            return out;
        }
        (void)CALL(SurfaceSet_IterPrev, (uint32_t)&nodeSlot);
        cur = nodeSlot;
    }

    uint32_t curKey = ((TreeNode *)cur)->key;
    uint32_t keyNow = *(uint32_t *)key;
    if (curKey < keyNow) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self,
                               (uint32_t)&keySlot, terminal, candidate, (uint32_t)key);
        uint32_t nodeVal = *(uint32_t *)r;
        out[0] = nodeVal;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u);
    out[0] = cur;
    out[1] = flag;
    return out;
}
