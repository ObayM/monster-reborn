#include "../decomp.h"

GAME_FN(0x599e00, CDECLCALL, uint32_t, sub_599e00, (uint32_t param_1, uint32_t param_2)) {
    uint32_t addr = 0xa566f0u + 4u * (param_2 + (param_1 & 1u) * 0x351u);
    return CALL_CDECL(0x568bd0, addr);
}
