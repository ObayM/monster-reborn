#include "../decomp.h"

/* forwards eight stack arguments in a reordered form to Wipe_SmearColumnsRun */
GAME_FN(0x557f20, CDECLCALL, uint32_t, Wipe_SmearColumnsBack, (
    uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4,
    uint32_t param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8))
{
    return CALL(Wipe_SmearColumnsRun,
                      param_2, param_1, param_3, param_4, param_5,
                      0, param_6, param_7, param_8);
}
