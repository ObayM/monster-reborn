#include "../decomp.h"

/* forwards to 0x5b32a0 when the word at param_2 maps to value 0x16, otherwise returns 0 */
GAME_FN(0x5b3400, CDECLCALL, uint32_t, sub_5b3400, (uint32_t param_1, uint16_t *param_2)) {
    if (param_2 == 0)
        return 0;
    if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)*param_2) != 0x16)
        return 0;
    return CALL_CDECL(0x5b32a0, param_1, param_2);
}
