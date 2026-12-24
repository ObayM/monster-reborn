#include "../decomp.h"

/* CRT free(): releases a block through the small-block heap if it owns it, else HeapFree */
GAME_FN(0x5c50aa, CDECLCALL, void, CrtFree_5c50aa, (void *p)) {
    if (p != NULL) {
        uint32_t region;
        CALL_CDECL(0x5c646e, 9);
        region = CALL_CDECL(0x5ca2c3, (uint32_t)p);
        if (region != 0) {
            CALL_CDECL(0x5ca2ee, region, (uint32_t)p);
            CALL_CDECL(0x5c64cf, 9);
            return;
        }
        CALL_CDECL(0x5c64cf, 9);
        CALL_STD(GAME_VAR(uint32_t, 0x5da168), GAME_VAR(uint32_t, 0xa596fc), 0, (uint32_t)p);
    }
}
