#include "../decomp.h"

/* forwards the first argument to two functions, the second called as a method on the first's result */
GAME_FN(0x494000, CDECLCALL, uint32_t, WindowHandlers_RemoveForCurrentThread, (uint32_t handler)) {
    uint32_t app = CALL(ThreadTable_GetApp, handler);
    return CALL(WindowHandlers_Remove, app + 0x50, handler);
}
