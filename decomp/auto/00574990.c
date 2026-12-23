#include "../decomp.h"

/* thin wrapper that forwards three arguments plus a constant 1 to 0x5749b0 */
GAME_FN(0x574990, CDECLCALL, uint32_t, sub_574990, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL_CDECL(0x5749b0, a, b, c, 1);
}
