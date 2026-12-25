#include "../decomp.h"

/* face-down spells and traps that may be used, of one kind or all */
GAME_FN(0x56aa50, CDECLCALL, uint32_t, Field_CountSetReady, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Field_CountSetReadyIn, 0xa55d64, param_1, param_2);
}
