#include "../decomp.h"

GAME_FN(0x5b3440, CDECLCALL, uint32_t, sub_5b3440, (uint32_t param_1, uint16_t *param_2)) {
    if (param_2 == 0)
        return 0;
    if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)*param_2) != 0x15)
        return 0;
    return CALL_CDECL(0x5b32a0, param_1, param_2);
}
