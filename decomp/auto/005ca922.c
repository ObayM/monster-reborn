#include "../decomp.h"

/* CRT small-block heap: allocate a new region descriptor (0x14 bytes) with its 0x41c4 header and 1MB reserved address range */
GAME_FN(0x5ca922, CDECLCALL, uint32_t *, Sbh_AllocRegion, (void)) {
    uint32_t *r;
    uint32_t cnt = Sbh_RegionCount;
    uint32_t cap = Sbh_RegionRoom;
    if (cnt == cap) {
        uint32_t p = WIN32(HeapReAlloc, Heap_Handle, 0, Sbh_Regions, (cap * 5 + 0x50) << 2);
        if (p == 0) {
            return (uint32_t *)0;
        }
        Sbh_RegionRoom += 0x10;
        Sbh_Regions = p;
        cnt = Sbh_RegionCount;
    }
    r = (uint32_t *)(Sbh_Regions + cnt * 0x14);
    {
        uint32_t h = WIN32(HeapAlloc, Heap_Handle, 8, 0x41c4);
        r[4] = h;
        if (h == 0) {
            return (uint32_t *)0;
        }
    }
    {
        uint32_t v = WIN32(VirtualAlloc, 0, 0x100000, 0x2000, 4);
        r[3] = v;
        if (v == 0) {
            WIN32(HeapFree, Heap_Handle, 0, r[4]);
            return (uint32_t *)0;
        }
    }
    r[2] = 0xffffffff;
    r[0] = 0;
    r[1] = 0;
    Sbh_RegionCount += 1;
    *(uint32_t *)r[4] = 0xffffffff;
    return r;
}
