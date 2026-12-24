#include "../decomp.h"

GAME_FN(0x5c3355, CDECLCALL, uint32_t, sub_5c3355, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    return CALL_CDECL(0x5c64e4,
        param_1,
        *(uint32_t *)(param_2 + 0x0c),
        param_3,
        0,
        *(uint32_t *)(param_2 + 0x08),
        *(uint32_t *)(param_2 + 0x10),
        param_2,
        0);
}
