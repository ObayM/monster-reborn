/* the C library's small-block heap: Sbh_Regions is Sbh_RegionCount of these, each covering 1 MB */
#pragma once
#include "std.h"

typedef struct SbhRegion {
    uint32_t free_lists_low;    /* 0x00  which size classes 0..31 have a free block */
    uint32_t free_lists_high;   /* 0x04  and 32..63 */
    uint32_t unused_groups;     /* 0x08  a bit per 32 KB group not committed */
    uint8_t *base;              /* 0x0c  the reserved 1 MB */
    void *header;               /* 0x10  free lists of every group */
} SbhRegion;
_Static_assert(sizeof(SbhRegion) == 0x14, "SbhRegion");
_Static_assert(offsetof(SbhRegion, base) == 0x0c, "SbhRegion.base");
