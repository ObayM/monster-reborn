#include "../decomp.h"

GAME_FN(0x59de70, CDECLCALL, uint32_t, Effect_AskTarget, (uint16_t *param_1, uint32_t param_2)) {
    int32_t idx = (int32_t)CALL(Effect_Find, (uint32_t)*param_1);
    if (idx < 0)
        return 1;

    uint32_t fn = *(uint32_t *)(ADDR(Effect_AskFn) + (uint32_t)idx * 0x18);
    if (fn == 0)
        return 1;

    return CALL_CDECL(fn, param_1, param_2);
}
