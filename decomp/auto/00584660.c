#include "../decomp.h"

/* Checks bits in a status word and dispatches to one of two handlers. */
GAME_FN(0x584660, CDECLCALL, uint32_t, sub_584660_584660, (uint8_t *param_1, uint32_t param_2)) {
    uint16_t status = *(uint16_t *)(param_1 + 2);

    if ((status & 0x3000) != 0x2000) {
        return CALL_CDECL(0x584500, param_1, param_2);
    }

    uint32_t result = CALL_CDECL(0x5784e0, 1 - (status & 1), 500);
    return result & 0xffff0000u;
}
