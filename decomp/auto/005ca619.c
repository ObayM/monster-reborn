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
