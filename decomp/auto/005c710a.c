#include "../decomp.h"

/* calls every non-NULL function pointer in [begin, end) with no arguments */
GAME_FN(0x5c710a, CDECLCALL, void, CallAllPtrs_5c710a, (uint32_t *begin, uint32_t *end)) {
    while ((uint32_t)begin < (uint32_t)end) {
        uint32_t fn = *begin;
        if (fn != 0) {
            CALL_CDECL(fn);
        }
        begin += 1;
    }
}
