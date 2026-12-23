#include "../decomp.h"

/* Dispatches a card-related call through a 24-byte-entry handler table */
GAME_FN(0x59de70, CDECLCALL, uint32_t, Card_Dispatch_59de70, (uint16_t *param_1, uint32_t param_2)) {
    int32_t idx = (int32_t)CALL_CDECL(0x59dbe0, (uint32_t)*param_1);
    if (idx < 0)
        return 1;

    uint32_t fn = *(uint32_t *)(0x5ed0bc + (uint32_t)idx * 0x18);
    if (fn == 0)
        return 1;

    return CALL_CDECL(fn, param_1, param_2);
}
