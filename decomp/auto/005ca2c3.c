#include "../decomp.h"

/* find the 0x14-byte entry in the table whose base (field 0xc) is within 1MB below the given address */
GAME_FN(0x5ca2c3, CDECLCALL, uint32_t, Sbh_FindRegion, (uint32_t addr)) {
    uint32_t p = Sbh_Regions;
    uint32_t end = p + Sbh_RegionCount * 0x14;
    while (p < end) {
        if ((addr - FIELD(uint32_t, p, 0xc)) < 0x100000) {
            return p;
        }
        p += 0x14;
    }
    return 0;
}
