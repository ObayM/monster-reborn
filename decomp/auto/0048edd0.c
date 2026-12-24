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
    uint8_t *frame = (uint8_t *)guest_frame();
    MapHeader *map;
    uint32_t cur;
    uint32_t last;
    uint8_t went_left;
    uint32_t adjusted;
    int do_insert;
    uint32_t outptr;
    uint32_t val;
    uint32_t flag_word;

    (void)out;

    map = self->map;
    went_left = 1;
    cur = map->root;
    CALL_THIS(0x5c1e2d, (uint32_t)(frame + 0x18));
    key = *(uint32_t *)(frame + 0x34);

    last = (uint32_t)map;
    while (cur != GAME_VAR(uint32_t, 0x5f3448)) {
        last = cur;
        went_left = (uint8_t)CALL_CDECL(0x48e4c0, key, cur + 0xc);
        if (went_left != 0)
            cur = ((TreeNode *)cur)->left;
        else
            cur = ((TreeNode *)cur)->right;
    }

    CALL_THIS(0x5c1ec9, (uint32_t)(frame + 0x18));

    do_insert = 0;
    adjusted = 0;
    if (self->forceInsert == 0) {
        *(uint32_t *)(frame + 0x14) = last;
        if (went_left != 0) {
            if (last == self->map->first) {
                do_insert = 1;
            } else {
                CALL_THIS(0x48f9c0, (uint32_t)(frame + 0x14));
                adjusted = *(uint32_t *)(frame + 0x14);
                if ((uint8_t)CALL_CDECL(0x48e4c0, adjusted + 0xc, key) != 0)
                    do_insert = 1;
            }
        } else {
            adjusted = last;
            if ((uint8_t)CALL_CDECL(0x48e4c0, adjusted + 0xc, key) != 0)
                do_insert = 1;
        }
    } else {
        do_insert = 1;
    }

    if (do_insert != 0) {
        uint32_t ret = CALL_THIS(0x48f6b0, (uint32_t)self, (uint32_t)(frame + 0x34), cur, last, key);
        val = *(uint32_t *)ret;
        outptr = *(uint32_t *)(frame + 0x30);
        frame[0x1c] = 1;
        flag_word = *(uint32_t *)(frame + 0x1c);
        *(uint32_t *)outptr = val;
        *(uint32_t *)(outptr + 4) = flag_word;
    } else {
        outptr = *(uint32_t *)(frame + 0x30);
        adjusted = *(uint32_t *)(frame + 0x14);
        frame[0x1c] = 0;
        *(uint32_t *)outptr = adjusted;
        flag_word = *(uint32_t *)(frame + 0x1c);
        *(uint32_t *)(outptr + 4) = flag_word;
    }
    return outptr;
}
