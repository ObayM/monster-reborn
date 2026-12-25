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
