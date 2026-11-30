#include "../decomp.h"

/* CRT _msize: returns usable size of a heap block (small-block heap or HeapSize) */
GAME_FN(0x5c725c, CDECLCALL, uint32_t, Msize_5c725c, (void *ptr)) {
    uint32_t size;
    CALL_CDECL(0x5c646e, 9);
    if (CALL_CDECL(0x5ca2c3, ptr) != 0) {
        size = FIELD(uint32_t, ptr, -4) - 9;
        CALL_CDECL(0x5c64cf, 9);
    } else {
        CALL_CDECL(0x5c64cf, 9);
        size = CALL_STD(GAME_VAR(uint32_t, 0x5da11c), GAME_VAR(uint32_t, 0xa596fc), 0, ptr);
    }
    return size;
}
