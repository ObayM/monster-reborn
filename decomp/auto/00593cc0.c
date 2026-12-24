#include "../decomp.h"

/* calls 0x592a50 with the object and 1 - (flags & 1), then returns 1 */
GAME_FN(0x593cc0, CDECLCALL, uint32_t, sub_593cc0, (uint8_t *param_1)) {
    uint32_t edx = 1u - ((uint32_t)FIELD(uint8_t, param_1, 2) & 1u);
    CALL_CDECL(0x592a50, param_1, edx);
    return 1;
}
