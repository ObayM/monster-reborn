#include "../decomp.h"

GAME_FN(0x5bce50, CDECLCALL, uint32_t, sub_5bce50_5bce50, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    if ((GAME_VAR(uint8_t, 0xa57810) & 2) != 0) {
        uint32_t state = GAME_VAR(uint32_t, 0xa57810);
        if ((((state >> 2) & 1) == param_1) && ((state & 0x1f8) == 0x18)) {
            GAME_VAR(uint16_t, 0xa57814) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa57814) + (uint16_t)param_3);
            return param_3 & 0xffff;
        }
    }
    return CALL_CDECL(0x5bcc70, param_1, 3, param_2, param_3);
}
