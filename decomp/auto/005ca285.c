#include "../decomp.h"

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
