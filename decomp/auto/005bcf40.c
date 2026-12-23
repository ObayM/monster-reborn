#include "../decomp.h"

/* forwards to sub_5bcc70 with id 0xd and a zero flag */
GAME_FN(0x5bcf40, CDECLCALL, uint32_t, sub_5bcf40_5bcf40, (uint32_t param_1, uint32_t param_2)) {
    return CALL_CDECL(0x5bcc70, param_1, 0xd, param_2, 0);
}
