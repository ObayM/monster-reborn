#include "../decomp.h"

/* Returns 0x5f23d4 if arg is null, otherwise calls 0x402560 with arg + 0x1f4 */
GAME_FN(0x402590, CDECLCALL, uint32_t, sub_402590, (uint32_t arg)) {
    if (arg == 0) {
        return 0x5f23d4;
    }
    return CALL_CDECL(0x402560, arg + 0x1f4);
}
