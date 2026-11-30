#include "../decomp.h"

/* calls a helper and returns its result offset by 8 */
GAME_FN(0x5c8513, CDECLCALL, uint32_t, sub_5c8513, (void)) {
    return CALL_CDECL(0x5c6db3) + 8;
}
