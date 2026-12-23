#include "../decomp.h"

/* dispatch a card command to its handler from a table, returning 1 if unknown or missing */
GAME_FN(0x59de30, CDECLCALL, uint32_t, Card_InvokeHandler_59de30, (void *param_1, uint32_t param_2)) {
    int32_t idx = CALL_CDECL((uint32_t)0x59dbe0, (uint32_t)*(uint16_t *)param_1);

    if (idx < 0) {
        return 1;
    }
    uint32_t fn = *(uint32_t *)(0x5ed0b8 + (uint32_t)idx * 0x18);
    if (fn == 0) {
        return 1;
    }
    return CALL_CDECL(fn, param_1, param_2);
}
