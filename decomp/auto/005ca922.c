#include "../decomp.h"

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
