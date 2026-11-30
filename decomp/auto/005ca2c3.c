#include "../decomp.h"

/* find the 0x14-byte entry in the table whose base (field 0xc) is within 1MB below the given address */
GAME_FN(0x5ca2c3, CDECLCALL, uint32_t, Table_FindRegion_5ca2c3, (uint32_t addr)) {
    uint32_t p = GAME_VAR(uint32_t, 0xa596f8);
    uint32_t end = p + GAME_VAR(uint32_t, 0xa596f4) * 0x14;
    while (p < end) {
        if ((addr - FIELD(uint32_t, p, 0xc)) < 0x100000) {
            return p;
        }
        p += 0x14;
    }
    return 0;
}
