#include "../decomp.h"

GAME_FN(0x48dd00, CDECLCALL, void, sub_48dd00, (uint32_t param_1, uint32_t param_2)) {
    if (CALL_CDECL(0x44b980) != 0) {
        uint32_t self = GAME_VAR(uint32_t, 0x5f340c);
        CALL_THIS(0x48da50, self, param_1, param_2);
    }
}
