#include "../decomp.h"

/* dispatches an object-2 check to one of two handlers based on a global config nibble */
GAME_FN(0x594b70, CDECLCALL, uint32_t, sub_594b70, (uint32_t param_1, uint32_t param_2)) {
    uint8_t d = GAME_VAR(uint8_t, 0xa54e5c);
    uint8_t dl = (uint8_t)((d >> 1) & 3);
    uint8_t cl = (uint8_t)(*(uint8_t *)(param_1 + 2) & 1);
    if (((dl >> cl) & 1) != 0) {
        return CALL_CDECL(0x5b3fa0, param_1, param_2, 0);
    }
    return CALL_CDECL(0x593440, param_1, param_2);
}
