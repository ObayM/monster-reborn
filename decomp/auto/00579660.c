#include "../decomp.h"

GAME_FN(0x579660, CDECLCALL, uint32_t, sub_579660_579660, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t uVar1 = CALL_CDECL(0x5700f0, param_1, 0xd, param_2);
    return CALL_CDECL(0x579330, param_1, 0xd, param_2, uVar1, param_3);
}
