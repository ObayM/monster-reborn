#include "../decomp.h"

/* returns 1 only when both subordinate checks succeed */
GAME_FN(0x5b5ab0, CDECLCALL, uint32_t, sub_5b5ab0, (uint32_t a, uint32_t b)) {
    if (CALL_CDECL(0x5b4890, a, b) != 0) {
        if (CALL_CDECL(0x5b5a20, a, b) != 0) {
            return 1;
        }
    }
    return 0;
}
