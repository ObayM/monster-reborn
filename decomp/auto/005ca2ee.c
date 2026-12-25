#include "../types/small_heap.h"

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

/* what SbhRegion's header points to */
struct SbhVector {
    uint32_t unknown0;
    uint8_t list_groups[64];    /* 0x04  how many groups have something in that list */
    uint32_t bits_low[32];      /* 0x44  by group, which of lists 0 to 31 have something */
    uint32_t bits_high[32];     /* 0xc4  the same for 32 to 63 */
    struct SbhGroup groups[];   /* 0x144 */
};
_Static_assert(sizeof(struct SbhGroup) == 0x204 && offsetof(struct SbhVector, groups) == 0x144, "SbhVector");

static uint32_t ld32(uint32_t a) { return *(uint32_t *)(uintptr_t)a; }
static void st32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static uint8_t ld8(uint32_t a) { return *(uint8_t *)(uintptr_t)a; }
static void st8(uint32_t a, uint8_t v) { *(uint8_t *)(uintptr_t)a = v; }

static struct SbhNode *node_at(uint32_t addr)
{
    return (struct SbhNode *)(uintptr_t)addr;
}

static void node_unlink(struct SbhNode *node)
{
    node_at(node->prev)->next = node->next;
    node_at(node->next)->prev = node->prev;
}

static void node_insert(struct SbhNode *node, uint32_t head)
{
    node->next = node_at(head)->next;
    node->prev = head;
    node_at(head)->next = (uint32_t)(uintptr_t)node;
    node_at(node->next)->prev = (uint32_t)(uintptr_t)node;
}

static uint32_t sar4(uint32_t x)
{
    return (x >> 4) | ((x & 0x80000000u) ? 0xf0000000u : 0u);
}

/* the list idx of group page lost its last block */
static void bucket_clear(uint32_t arena, uint32_t base, uint32_t page, uint32_t idx)
{
    struct SbhRegion *region = (struct SbhRegion *)(uintptr_t)arena;
    struct SbhVector *vector = (struct SbhVector *)(uintptr_t)base;
    if (idx < 0x20u) {
        uint32_t mask = ~(0x80000000u >> (idx & 31u));
        vector->bits_low[page] &= mask;
        if (--vector->list_groups[idx] == 0)
            FIELD(uint32_t, region, 0) &= mask;
    } else {
        uint32_t mask = ~(0x80000000u >> ((idx - 0x20u) & 31u));
        vector->bits_high[page] &= mask;
        if (--vector->list_groups[idx] == 0)
            FIELD(uint32_t, region, 4) &= mask;
    }
}

static void bucket_set(uint32_t arena, uint32_t base, uint32_t page, uint32_t idx)
{
    struct SbhVector *vector = (struct SbhVector *)(uintptr_t)base;
    uint8_t old = vector->list_groups[idx]++;
    if (idx < 0x20u) {
        if (old == 0)
            st32(arena, ld32(arena) | (0x80000000u >> (idx & 31u)));
        vector->bits_low[page] |= 0x80000000u >> (idx & 31u);
    } else {
        uint32_t sh = (idx - 0x20u) & 31u;
        if (old == 0)
            st32(arena + 4u, ld32(arena + 4u) | (0x80000000u >> sh));
        vector->bits_high[page] |= 0x80000000u >> sh;
    }
}

/* The CRT's small-block heap: a region holds 32 groups of 0x8000 bytes, every group has 64 doubly
 * linked free lists, one per block size. */

/* returns a block to the pool's free lists and releases its page when the group empties */
GAME_FN(0x5ca2ee, CDECLCALL, uint32_t, Sbh_FreeBlock, (uint32_t arena, uint32_t block))
{
    struct SbhRegion *region = (struct SbhRegion *)(uintptr_t)arena;
    uint32_t vector_at = FIELD(uint32_t, region, 0x10);
    uint32_t page = (block - FIELD(uint32_t, region, 0xc)) >> 15;
    uint32_t node = block - 4u;
    uint32_t size = node_at(node)->size - 1;
    uint32_t prev_size = ld32(node - 4);   /* the size word at the end of the block before */
    uint32_t group = (uint32_t)(uintptr_t)&((struct SbhVector *)(uintptr_t)vector_at)->groups[page];
    uint32_t next_size = node_at(node + size)->size;

    /* merge with the next block when it is free too */
    if ((next_size & 1u) == 0) {
        uint32_t idx = sar4(next_size) - 1u;
        if (idx > 0x3fu)
            idx = 0x3fu;

        if (node_at(node + size)->next == node_at(node + size)->prev)
            bucket_clear(arena, vector_at, page, idx);

        node_unlink(node_at(node + size));
        size += next_size;
    }

    uint32_t list = sar4(size) - 1u;
    if (list > 0x3fu)
        list = 0x3fu;

    uint32_t prev_used = prev_size & 1u;
    uint32_t prev_list = 0;
    uint32_t merged = node;

    /* and with the previous one */
    if (prev_used == 0) {
        node -= prev_size;
        prev_list = sar4(prev_size) - 1u;
        if (prev_list > 0x3fu)
            prev_list = 0x3fu;

        size += prev_size;
        list = sar4(size) - 1u;
        if (list > 0x3fu)
            list = 0x3fu;

        if (prev_list != list) {
            if (node_at(node)->next == node_at(node)->prev)
                bucket_clear(arena, vector_at, page, prev_list);

            node_unlink(node_at(node));
        }
        merged = node;
    }

    /* the merged block joins its list unless it already sits in it */
    if (prev_used != 0 || prev_list != list) {
        uint32_t head = group + list * 8u;
        node_insert(node_at(merged), head);

        if (node_at(merged)->next == node_at(merged)->prev)
            bucket_set(arena, vector_at, page, list);
    }

    node_at(merged)->size = size;
    st32(merged + size - 4, size);

    if (--((struct SbhGroup *)(uintptr_t)group)->busy != 0)
        return group;

    uint32_t p = Sbh_DeferredRegion;
    if (p != 0) {
        uint32_t deferred = Sbh_DeferredGroup;
        WIN32(VirtualFree, (deferred << 15) + ld32(p + 0xcu), 0x8000u, 0x4000u);

        deferred = Sbh_DeferredGroup;
        p = Sbh_DeferredRegion;
        ((struct SbhRegion *)(uintptr_t)p)->unused_groups |= 0x80000000u >> (deferred & 31);

        p = Sbh_DeferredRegion;
        deferred = Sbh_DeferredGroup;
        ((struct SbhVector *)(uintptr_t)FIELD(uint32_t, p, 0x10))->bits_high[deferred] = 0;

        p = Sbh_DeferredRegion;
        uint32_t vector = ld32(p + 0x10u);
        ((struct SbhVector *)(uintptr_t)vector)->list_groups[0x3f]--;

        p = Sbh_DeferredRegion;
        vector = ld32(p + 0x10u);
        if (((struct SbhVector *)(uintptr_t)vector)->list_groups[0x3f] == 0) {
            st32(p + 4u, ld32(p + 4u) & 0xfffffffeu);
            p = Sbh_DeferredRegion;
        }

        if (ld32(p + 8u) == 0xffffffffu) {
            WIN32(VirtualFree, ld32(p + 0xcu), 0u, 0x8000u);

            p = Sbh_DeferredRegion;
            WIN32(HeapFree, Heap_Handle, 0u, ld32(p + 0x10u));

            uint32_t regions = Sbh_RegionCount;
            uint32_t first = Sbh_Regions;
                        uint32_t dead = Sbh_DeferredRegion;
            uint32_t bytes = regions * sizeof(struct SbhRegion) - dead + first - sizeof(struct SbhRegion);
            CALL(Mem_MoveBytes, dead, dead + sizeof(struct SbhRegion), bytes);

            Sbh_RegionCount -= 1u;
            uint32_t kept = arena;
            if (kept > Sbh_DeferredRegion)
                kept -= sizeof(struct SbhRegion);
            Sbh_ScanRegion = Sbh_Regions;
            Sbh_DeferredRegion = kept;
            Sbh_DeferredGroup = page;
            return kept;
        }
    }

    Sbh_DeferredRegion = arena;
    Sbh_DeferredGroup = page;
    return arena;
}
