#include "../decomp.h"

/* checks a value's low 16 bits; if 0x16 and sub_56c460 reports nonzero, returns 0, else delegates */
GAME_FN(0x575190, CDECLCALL, uint32_t, sub_575190_575190,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    uint32_t v = CALL_CDECL(0x4025d0, param_5);
    if ((uint16_t)v == 0x16) {
        if (CALL_CDECL(0x56c460, param_1, param_2) != 0) {
            return 0;
        }
    }
    return CALL_CDECL(0x575210, param_1, param_2, param_3, param_4, 0);
}
