#include "../decomp.h"

/* CRT heap init: allocate initial 0x140-byte region block and reset heap bookkeeping */
GAME_FN(0x5ca285, CDECLCALL, uint32_t, Sbh_Init, (void)) {
    void *p = (void *)WIN32(HeapAlloc, Heap_Handle, 0, 0x140);
    GAME_VAR(void *, ADDR(Sbh_Regions)) = p;
    if (p == NULL) {
        return 0;
    }
    Sbh_DeferredRegion = 0;
    Sbh_RegionCount = 0;
    GAME_VAR(void *, ADDR(Sbh_ScanRegion)) = p;
    Sbh_RegionRoom = 0x10;
    return 1;
}
