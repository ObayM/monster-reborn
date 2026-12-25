/* Small-block heap */
#include "../types/small_heap.h"

/* CRT heap init: creates the process heap and initializes it, destroying it on failure */
GAME_FN(0x5ca249, CDECLCALL, uint32_t, Crt_HeapInit, (int32_t flags)) {
    uint32_t heap = WIN32(HeapCreate, (uint32_t)(flags == 0), 0x1000, 0);
    Heap_Handle = heap;
    if (heap == 0) {
        return 0;
    }
    if (CALL(Sbh_Init) != 0) {
        return 1;
    }
    WIN32(HeapDestroy, Heap_Handle);
    return 0;
}

/* CRT heap init: allocate initial 0x140-byte region block and reset heap bookkeeping */
GAME_FN(0x5ca285, CDECLCALL, uint32_t, Sbh_Init, (void)) {
    void *regions = (void *)WIN32(HeapAlloc, Heap_Handle, 0, 0x140);
    Sbh_Regions = (uint32_t)regions;
    if (regions == NULL) {
        return 0;
    }
    Sbh_DeferredRegion = 0;
    Sbh_RegionCount = 0;
    Sbh_ScanRegion = (uint32_t)regions;
    Sbh_RegionRoom = 0x10;
    return 1;
}

/* find the 0x14-byte entry in the table whose base (field 0xc) is within 1MB below the given address */
GAME_FN(0x5ca2c3, CDECLCALL, uint32_t, Sbh_FindRegion, (uint32_t addr)) {
    uint32_t region = Sbh_Regions;
    uint32_t end = region + Sbh_RegionCount * 0x14;
    while (region < end) {
        if (addr - FIELD(uint32_t, region, 0xc) < 0x100000) {
            return region;
        }
        region += 0x14;
    }
    return 0;
}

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

/* small block heap allocator: allocates a block from the sbh region headers (MSVC CRT __sbh_alloc_block) */
GAME_FN(0x5ca619, CDECLCALL, uint32_t, Sbh_AllocBlock, (uint32_t n)) {
    struct SbhRegion *regions_end = GAME_VAR(struct SbhRegion *, ADDR(Sbh_Regions))
        + GAME_VAR(int32_t, ADDR(Sbh_RegionCount));
    uint32_t size = (n + 0x17) & 0xfffffff0u;
    int32_t wanted = ((int32_t)size >> 4) - 1;
    uint32_t mask_low, mask_high;
    struct SbhRegion *region;
    uint32_t *groups;
    struct SbhGroup *group;
    struct SbhNode *block;
    int32_t group_number, list, rest, new_list;
    uint32_t bits, busy;

    /* the lists that hold blocks of at least this size */
    if (wanted < 0x20) {
        mask_low = 0xffffffffu >> (wanted & 31);
        mask_high = 0xffffffffu;
    } else {
        mask_low = 0;
        mask_high = 0xffffffffu >> ((wanted - 0x20) & 31);
    }

    /* a region with such a block, else one that can take another group */
    {
        struct SbhRegion *start = GAME_VAR(struct SbhRegion *, ADDR(Sbh_ScanRegion));
        struct SbhRegion *first = GAME_VAR(struct SbhRegion *, ADDR(Sbh_Regions));
        region = start;
        while (region < regions_end
            && (((region->free_lists_high & mask_high) | (region->free_lists_low & mask_low)) == 0))
            region++;
        if (region == regions_end) {
            region = first;
            while (region < start
                && (((region->free_lists_high & mask_high) | (region->free_lists_low & mask_low)) == 0))
                region++;
            if (region == start) {
                while (region < regions_end && region->unused_groups == 0)
                    region++;
                if (region == regions_end) {
                    region = first;
                    while (region < start && region->unused_groups == 0)
                        region++;
                    if (region == start) {
                        region = (struct SbhRegion *)CALL(Sbh_AllocRegion);
                        if (region == NULL)
                            return 0;
                    }
                }
                bits = CALL(Sbh_AllocGroup, region);
                *(uint32_t *)FIELD(uint32_t, region, 0x10) = bits;
                if (*(int32_t *)FIELD(uint32_t, region, 0x10) == -1)
                    return 0;
            }
        }
    }

    GAME_VAR(struct SbhRegion *, ADDR(Sbh_ScanRegion)) = region;
    groups = (uint32_t *)FIELD(uint32_t, region, 0x10);
    struct SbhVector *vector = (struct SbhVector *)groups;
    group_number = (int32_t)groups[0];
    if (group_number == -1
        || (((vector->bits_high[group_number] & mask_high) | (vector->bits_low[group_number] & mask_low)) == 0)) {
        group_number = 0;
        if (((vector->bits_high[0] & mask_high) | (vector->bits_low[0] & mask_low)) == 0) {
            do {
                group_number++;
            } while (((vector->bits_high[group_number] & mask_high) | (vector->bits_low[group_number] & mask_low)) == 0);
        }
    }

    group = &vector->groups[group_number];
    list = 0;
    bits = vector->bits_low[group_number] & mask_low;
    if (bits == 0) {
        bits = vector->bits_high[group_number] & mask_high;
        list = 0x20;
    }
    while ((int32_t)bits >= 0) {
        bits <<= 1;
        list++;
    }

    block = *(struct SbhNode **)((char *)group + list * 8 + 4);
    rest = (int32_t)block->size - (int32_t)size;
    new_list = (rest >> 4) - 1;
    if (new_list > 0x3f)
        new_list = 0x3f;

    /* cut the block off the end of the free one, what is left may move to another list */
    if (new_list != list) {
        if (block->next == block->prev) {
            if (list < 0x20) {
                uint32_t mask = ~(0x80000000u >> (list & 31));
                vector->bits_low[group_number] &= mask;
                if (--vector->list_groups[list] == 0)
                    FIELD(uint32_t, region, 0) &= mask;
            } else {
                uint32_t mask = ~(0x80000000u >> ((list - 0x20) & 31));
                vector->bits_high[group_number] &= mask;
                if (--vector->list_groups[list] == 0)
                    FIELD(uint32_t, region, 4) &= mask;
            }
        }
        ((struct SbhNode *)(uintptr_t)block->prev)->next = block->next;
        ((struct SbhNode *)(uintptr_t)block->next)->prev = block->prev;
        if (rest != 0) {
            uint32_t *head = (uint32_t *)((char *)group + new_list * 8);
            block->next = head[1];
            block->prev = (uint32_t)head;
            head[1] = (uint32_t)block;
            ((struct SbhNode *)(uintptr_t)block->next)->prev = (uint32_t)block;
            if (block->next == block->prev) {
                uint8_t count = vector->list_groups[new_list];
                if (new_list < 0x20) {
                    vector->list_groups[new_list] = (uint8_t)(count + 1);
                    if (count == 0)
                        FIELD(uint32_t, region, 0) |= 0x80000000u >> (new_list & 31);
                    vector->bits_low[group_number] |= 0x80000000u >> (new_list & 31);
                } else {
                    vector->list_groups[new_list] = (uint8_t)(count + 1);
                    if (count == 0)
                        FIELD(uint32_t, region, 4) |= 0x80000000u >> ((new_list - 0x20) & 31);
                    vector->bits_high[group_number] |= 0x80000000u >> ((new_list - 0x20) & 31);
                }
            }
        }
    }
    if (rest != 0) {
        block->size = rest;
        *(uint32_t *)((char *)block + rest - 4) = (uint32_t)rest;
    }

    block = (struct SbhNode *)((char *)block + rest);
    block->size = size + 1;
    *(uint32_t *)((char *)block + size - 4) = size + 1;

    busy = group->busy++;
    if (busy == 0 && region == GAME_VAR(struct SbhRegion *, ADDR(Sbh_DeferredRegion))
        && group_number == GAME_VAR(int32_t, ADDR(Sbh_DeferredGroup)))
        GAME_VAR(struct SbhRegion *, ADDR(Sbh_DeferredRegion)) = NULL;

    groups[0] = (uint32_t)group_number;
    return (uint32_t)((char *)block + 4);
}

/* CRT small-block heap: allocate a new region descriptor (0x14 bytes) with its 0x41c4 header and 1MB reserved address range */
GAME_FN(0x5ca922, CDECLCALL, uint32_t *, Sbh_AllocRegion, (void)) {
    uint32_t count = Sbh_RegionCount;
    uint32_t room = Sbh_RegionRoom;
    if (count == room) {
        uint32_t regions = WIN32(HeapReAlloc, Heap_Handle, 0, Sbh_Regions, (room * 5 + 0x50) << 2);
        if (regions == 0) {
            return (uint32_t *)0;
        }
        Sbh_RegionRoom += 0x10;
        Sbh_Regions = regions;
        count = Sbh_RegionCount;
    }
    uint32_t *region = (uint32_t *)(Sbh_Regions + count * 0x14);
    uint32_t header = WIN32(HeapAlloc, Heap_Handle, 8, 0x41c4);
    region[4] = header;
    if (header == 0) {
        return (uint32_t *)0;
    }
    uint32_t reserved = WIN32(VirtualAlloc, 0, 0x100000, 0x2000, 4);
    region[3] = reserved;
    if (reserved == 0) {
        WIN32(HeapFree, Heap_Handle, 0, region[4]);
        return (uint32_t *)0;
    }
    region[2] = 0xffffffff;
    region[0] = 0;
    region[1] = 0;
    Sbh_RegionCount += 1;
    *(uint32_t *)region[4] = 0xffffffff;
    return region;
}

/* CRT small-block heap: commit a new 32KB group in a region and initialise its headers and free lists */
GAME_FN(0x5ca9d3, CDECLCALL, int32_t, Sbh_AllocGroup, (uint32_t region)) {
    struct SbhRegion *header = (struct SbhRegion *)(uintptr_t)region;
    uint32_t groups = FIELD(uint32_t, header, 0x10);
    uint32_t mask = header->unused_groups;
    uint32_t group = 0;
    while ((int32_t)mask >= 0) {
        mask <<= 1;
        group++;
    }
    uint32_t list_head = (uint32_t)(uintptr_t)&((struct SbhVector *)(uintptr_t)groups)->groups[group];
    uint32_t bucket = list_head;
    /* every list starts out empty, its head pointing to itself */
    for (int i = 0; i < 0x3f; i++) {
        ((struct SbhNode *)(uintptr_t)bucket)->prev = bucket;
        ((struct SbhNode *)(uintptr_t)bucket)->next = bucket;
        bucket += 8;
    }
    uint32_t group_base = (group << 15) + FIELD(uint32_t, header, 0xc);
    uint32_t allocated = WIN32(VirtualAlloc, group_base, 0x8000, 0x1000, 4);
    if (allocated == 0) {
        return -1;
    }
    uint32_t last_page = group_base + 0x7000;
    if (!(group_base > last_page)) {
        /* one free block of 0xff0 bytes in each page, between two words that stop the merging */
        uint32_t page = group_base + 0x10;
        uint32_t next;
        do {
            FIELD(uint32_t, page, -8) = 0xffffffff;
            FIELD(uint32_t, page, 0xfec) = 0xffffffff;
            next = page + 0xffc;
            ((struct SbhNode *)(uintptr_t)(page - 4))->size = 0xff0;
            ((struct SbhNode *)(uintptr_t)(page - 4))->next = next;
            next = page - 0x1004;
            ((struct SbhNode *)(uintptr_t)(page - 4))->prev = next;
            FIELD(uint32_t, page, 0xfe8) = 0xff0;
            page += 0x1000;
            next = page - 0x10;
        } while (next <= last_page);
    }
    uint32_t entry = list_head + 0x1f8;
    uint32_t node = group_base + 0xc;
    ((struct SbhNode *)(uintptr_t)entry)->next = node;
    ((struct SbhNode *)(uintptr_t)node)->prev = entry;
    node = last_page + 0xc;
    ((struct SbhNode *)(uintptr_t)entry)->prev = node;
    ((struct SbhNode *)(uintptr_t)node)->next = entry;
    /* only list 63 of the new group has something: one block per page */
    struct SbhVector *vector = (struct SbhVector *)(uintptr_t)groups;
    vector->bits_low[group] = 0;
    vector->bits_high[group] = 1;
    uint8_t groups_used = vector->list_groups[0x3f]++;
    if (groups_used == 0) {
        FIELD(uint32_t, header, 4) |= 1;
    }
    header->unused_groups &= ~(0x80000000u >> (group & 31));
    return (int32_t)group;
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
