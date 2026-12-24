#include "../decomp.h"

/* returns 1 if bits 0x30 of field at +3 are set, else delegates to 0x5b5010 */
GAME_FN(0x5b5040, CDECLCALL, uint32_t, sub_5b5040, (uint8_t *param_1, uint32_t param_2)) {
    if ((*(uint8_t *)(param_1 + 3) & 0x30) != 0) {
        return 1;
    }
    return CALL_CDECL(0x5b5010, param_1, param_2);
}
