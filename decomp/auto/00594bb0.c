#include "../decomp.h"

GAME_FN(0x594bb0, CDECLCALL, uint32_t, sub_594bb0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t v = (GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    uint32_t s = param_1[2] & 1;
    if ((v >> s) & 1) {
        return CALL_CDECL(0x5b3fa0, param_1, param_2, 0x3ec);
    }
    return CALL_CDECL(0x593440, param_1, param_2);
}
