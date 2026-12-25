#include "../decomp.h"

struct SbhNode {
    uint32_t size;   /* 0x00: block size in bytes, bit 0 set while the block is in use */
    uint32_t next;   /* 0x04 */
    uint32_t prev;   /* 0x08 */
};

/* one 0x8000 byte group's blocks in use and the two links of each of its 64 lists */
struct SbhGroup {
    uint32_t busy;
    struct { uint32_t first, last; } list[64];
};

/* what SbhRegion's region points to */
struct SbhVector {
    uint32_t unknown0;
    uint8_t list_groups[64];    /* 0x04  how many groups have something in that list */
    uint32_t bits_low[32];      /* 0x44  by group, which of lists 0 to 31 have something */
    uint32_t bits_high[32];     /* 0xc4  the same for 32 to 63 */
    struct SbhGroup groups[];   /* 0x144 */
};
_Static_assert(sizeof(struct SbhGroup) == 0x204 && offsetof(struct SbhVector, groups) == 0x144, "SbhVector");

static struct SbhNode *node_at(uint32_t addr)
{
    return (struct SbhNode *)(uintptr_t)addr;
}

static void node_unlink(struct SbhNode *node)
{
    node_at(node->prev)->next = node->next;
    node_at(node->next)->prev = node->prev;
}

/* the list a block of this size lives in */
static uint32_t list_of_size(int32_t size)
{
    uint32_t idx = (size >> 4) - 1;
    return idx > 0x3f ? 0x3f : idx;
}

/* the list idx of group page lost its last block */
static void sbh_clear_bit(uint32_t *region, uint32_t vector_at, uint32_t group, uint32_t index) {
    struct SbhVector *vector = (struct SbhVector *)(uintptr_t)vector_at;
    uint32_t mask;
    if (index < 0x20) {
        mask = ~(0x80000000u >> (index & 31));
        vector->bits_low[group] &= mask;
        if (--vector->list_groups[index] == 0) region[0] &= mask;
    } else {
        mask = ~(0x80000000u >> ((index - 0x20) & 31));
        vector->bits_high[group] &= mask;
        if (--vector->list_groups[index] == 0) region[1] &= mask;
    }
}

/* link a free block into its size-class list, counting it and setting the bitmap bits */
static void sbh_insert(uint32_t *region, uint32_t vector_at, uint32_t group, uint32_t head, uint32_t node,
    uint32_t index) {
    uint8_t old_count;
    struct SbhVector *vector = (struct SbhVector *)(uintptr_t)vector_at;
    node_at(node)->next = node_at(head)->next;
    node_at(node)->prev = head;
    node_at(head)->next = node;
    node_at(node_at(node)->next)->prev = node;
    if (node_at(node)->next == node_at(node)->prev) {
        old_count = vector->list_groups[index]++;
        if (index < 0x20) {
            if (old_count == 0) region[0] |= 0x80000000u >> (index & 31);
            vector->bits_low[group] |= 0x80000000u >> (index & 31);
        } else {
            if (old_count == 0) region[1] |= 0x80000000u >> ((index - 0x20) & 31);
            vector->bits_high[group] |= 0x80000000u >> ((index - 0x20) & 31);
        }
    }
}

/* resizes a block where it is, 0 when there is no room behind it */
GAME_FN(0x5caace, CDECLCALL, uint32_t, Sbh_ResizeBlock, (uint32_t *region, uint32_t block, int32_t newsize)) {
    uint32_t vector_at = FIELD(uint32_t, region, 0x10);    /* SbhRegion.region */
    int32_t want = (int32_t)(((uint32_t)newsize + 0x17) & 0xfffffff0u);
    uint32_t group = (block - FIELD(uint32_t, region, 0xc)) >> 15;
    uint32_t heads = (uint32_t)(uintptr_t)&((struct SbhVector *)(uintptr_t)vector_at)->groups[group];
    int32_t size = FIELD(int32_t, block, -4) - 1;    /* bit 0 says it is in use */
    uint32_t next = block + size - 4;
    uint32_t next_size = node_at(next)->size;
    uint32_t index;

    if (want > size) {
        int32_t rest;
        uint32_t node;
        if ((next_size & 1) != 0 || (int32_t)(next_size + size) < want) return 0;
        index = list_of_size(next_size);
        if (node_at(next)->next == node_at(next)->prev)
            sbh_clear_bit(region, vector_at, group, index);
        node_unlink(node_at(next));
        rest = (int32_t)(next_size + (uint32_t)(size - want));
        if (rest > 0) {
            node = block - 4 + want;
            index = list_of_size(rest);
            sbh_insert(region, vector_at, group, heads + index * 8, node, index);
            FIELD(int32_t, node, 0) = rest;
            FIELD(int32_t, node + rest - 4, 0) = rest;
        }
        FIELD(uint32_t, block, -4) = (uint32_t)want + 1;
        FIELD(uint32_t, block - 8 + want, 0) = (uint32_t)want + 1;
    } else if (want < size) {
        uint32_t node;
        int32_t left = size - want;
        uint32_t next_index;
        FIELD(uint32_t, block, -4) = (uint32_t)want + 1;
        node = block - 4 + want;
        index = (uint32_t)(left >> 4) - 1;
        FIELD(uint32_t, node, -4) = (uint32_t)want + 1;
        if (index > 0x3f) index = 0x3f;
        if ((next_size & 1) == 0) {
            next_index = list_of_size(next_size);
            if (node_at(next)->next == node_at(next)->prev)
                sbh_clear_bit(region, vector_at, group, next_index);
            node_unlink(node_at(next));
            left = (int32_t)((uint32_t)left + next_size);
            index = list_of_size(left);
        }
        sbh_insert(region, vector_at, group, heads + index * 8, node, index);
        FIELD(int32_t, node, 0) = left;
        FIELD(int32_t, node + left - 4, 0) = left;
    }
    return 1;
}
