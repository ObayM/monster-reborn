#include "../decomp.h"

/* passes the low flag bit of the second byte to sub_592a50, always returns 1 */
GAME_FN(0x593ca0, CDECLCALL, uint32_t, sub_593ca0, (uint8_t *param_1)) {
    CALL_CDECL(0x592a50, param_1, (uint32_t)(param_1[2] & 1));
    return 1;
}
