#include "../decomp.h"

/* returns nonzero if the given memory range is writable */
GAME_FN(0x5ccdc8, CDECLCALL, uint32_t, Mem_IsWritable_5ccdc8, (void *ptr, uint32_t size)) {
    uint32_t ok = 1;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da0e4), ptr, size) != 0) {
        ok = 0;
    }
    return ok;
}
