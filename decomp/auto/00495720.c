#include "../decomp.h"

/* a node of the map's tree: three links, the stored key/value pair, and the nil flag.
 * Only the links and the flag are touched here */
typedef struct MapNode {
    struct MapNode *left;    /* 0x00 */
    struct MapNode *parent;  /* 0x04 */
    struct MapNode *right;   /* 0x08 */
    uint32_t pair[2];        /* 0x0c */
    uint32_t is_nil;         /* 0x14 */
} MapNode;

/* constructs an empty map: copies the two one-byte compare/allocator objects and creates the shared nil node once */
GAME_FN(0x495720, THISCALL, uint32_t, ComMap_Construct, (uint8_t *self, uint8_t *alloc, uint8_t *compare)) {
    uint32_t dummy[2];
    self[0] = *compare;
    self[1] = *alloc;
    self[8] = 0;
    CALL(CritSec_Enter, &dummy[0]);

    if (ComMap_Nil == 0) {
        MapNode *nil = (MapNode *)CALL(Mem_Alloc, 0x18);
        nil->parent = NULL;
        nil->is_nil = 1;
        ComMap_Nil = (uint32_t)nil;
        nil->left = NULL;
        *(uint32_t *)(ComMap_Nil + 8) = 0;
    }
    ComMap_NilUsers++;

    uint32_t nil = ComMap_Nil;
    MapNode *header = (MapNode *)CALL(Mem_Alloc, 0x18);
    header->parent = (MapNode *)nil;
    header->is_nil = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)header;
    FIELD(uint32_t, self, 0xc) = 0;
    header->left = header;

    header = (MapNode *)FIELD(uint32_t, self, 4);
    header->right = header;
    CALL_THIS(AT_CritSec_Leave, &dummy[0]);
    return (uint32_t)self;
}
