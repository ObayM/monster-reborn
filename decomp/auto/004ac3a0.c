#include "../pixels.h"
#include "../types/surface.h"

/* tree lookup/insertion returning a node and an insertion flag into out[0..1] */
typedef struct SurfaceNode SurfaceNode;
struct SurfaceNode {
    uint32_t left;   /* 0x00 */
    uint32_t parent; /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t key;    /* 0x0c */
};
_Static_assert(offsetof(SurfaceNode, left) == 0 && offsetof(SurfaceNode, right) == 8 &&
               offsetof(SurfaceNode, key) == 0xc, "SurfaceNode");

typedef struct MapHeader MapHeader;
struct MapHeader {
    uint32_t minNode; /* 0x00 */
    uint32_t root;    /* 0x04 */
};
_Static_assert(offsetof(MapHeader, minNode) == 0 && offsetof(MapHeader, root) == 4, "MapHeader");

GAME_FN(0x4ac3a0, THISCALL, uint32_t *, SurfaceSet_Insert,
        (SurfaceSet *self, uint32_t *out, uint32_t *key))
{
    uint32_t lock = ORIG_STACK(uint32_t, 0x14);
    uint32_t header = self->head;
    uint32_t candidate = header;
    uint32_t node = ((MapHeader *)header)->root;
    uint32_t keySlot = (uint32_t)key;
    uint32_t keyValue = 0;
    uint8_t less = 1;
    uint32_t sentinel;

    (void)CALL(CritSec_Enter, (uint32_t)&lock);

    sentinel = Surface_RegistryNil;
    if (node != sentinel) {
        keyValue = *(uint32_t *)key;
        do {
            uint32_t nodeKey = ((SurfaceNode *)node)->key;
            candidate = node;
            less = (uint8_t)(keyValue < nodeKey);
            if (less)
                node = ((SurfaceNode *)node)->left;
            else
                node = ((SurfaceNode *)node)->right;
        } while (node != sentinel);
    }

    (void)CALL_THIS(AT_CritSec_Leave, (uint32_t)&lock);

    if (self->multi != 0) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                          candidate, (uint32_t)key);
        out[0] = *(uint32_t *)r;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t cur = candidate;
    uint32_t nodeSlot = cur;
    if (less) {
        if (candidate == ((MapHeader *)self->head)->minNode) {
            uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                              candidate, (uint32_t)key);
            uint32_t nodeVal = *(uint32_t *)r;
            uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
            out[0] = nodeVal;
            out[1] = flag;
            return out;
        }
        (void)CALL(SurfaceSet_IterPrev, (uint32_t)&nodeSlot);
        cur = nodeSlot;
    }

    uint32_t curKey = ((SurfaceNode *)cur)->key;
    uint32_t keyNow = *(uint32_t *)key;
    if (curKey < keyNow) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                          candidate, (uint32_t)key);
        out[0] = *(uint32_t *)r;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u);
    out[0] = cur;
    out[1] = flag;
    return out;
}
