#include "../decomp.h"

/* if the global enable flag is set, passes a 0x7f/0 mask derived from a bool arg to FUN_005c13f0 */
GAME_FN(0x5c0360, CDECLCALL, uint32_t, sub_5c0360_5c0360, (uint32_t arg)) {
    uint32_t v;
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0;
    }
    v = (uint32_t)(-(int32_t)((arg & 0xff) != 0)) & 0x7f;
    CALL_CDECL(0x5c13f0, &v);
    return 1;
}
