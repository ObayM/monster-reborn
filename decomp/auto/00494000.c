#include "../decomp.h"

/* forwards the first argument to two functions, the second called as a method on the first's result */
GAME_FN(0x494000, CDECLCALL, uint32_t, WindowHandlers_RemoveForCurrentThread, (uint32_t param_1)) {
    uint32_t r = CALL(ThreadTable_GetApp, param_1);
    return CALL(WindowHandlers_Remove, (void *)(r + 0x50), param_1);
}
