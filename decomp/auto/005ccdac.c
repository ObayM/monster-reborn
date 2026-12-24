#include "../decomp.h"

/* returns nonzero if the memory range is readable */
GAME_FN(0x5ccdac, CDECLCALL, uint32_t, Memory_IsReadable_5ccdac, (void *ptr, uint32_t size)) {
    uint32_t bad = CALL_STD(GAME_VAR(uint32_t, 0x5da0b8), ptr, size);
    return bad ? 0 : 1;
}
