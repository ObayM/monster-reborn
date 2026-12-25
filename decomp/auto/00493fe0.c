#include "../decomp.h"

/* calls ThreadTable_GetApp then invokes method at offset 0x50 of the result, forwarding the original argument */
GAME_FN(0x493fe0, CDECLCALL, uint32_t, WindowHandlers_AddForCurrentThread, (uint32_t handler)) {
    uint32_t app = CALL(ThreadTable_GetApp, handler);
    return CALL(WindowHandlers_Add, app + 0x50, handler);
}
