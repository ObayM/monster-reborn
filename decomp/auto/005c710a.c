#include "../decomp.h"

/* calls every non-NULL function pointer in [begin, end) with no arguments */
GAME_FN(0x5c710a, CDECLCALL, void, Crt_CallAllPtrs, (uint32_t *begin, uint32_t *end)) {
    for (; (uint32_t)begin < (uint32_t)end; begin += 1) {
        uint32_t fn = *begin;
        if (fn != 0) {
            CALL_CDECL(fn);
        }
    }
}
