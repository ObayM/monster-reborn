#include "../decomp.h"

/* The screen whose surfaces are canvases, not DirectDraw surfaces. */
GAME_FN(0x494620, CDECLCALL, uint32_t, ThreadTable_GetCanvasDisplay, (void)) {
    uint32_t esi = ThreadTable_First;
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    CALL(Lockable_Enter, (uint8_t *)0x5f34a8);
    uint32_t end = ThreadTable_Last;
    if (esi != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, esi, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, esi, 4), 8);
                break;
            }
            esi += 8;
            if (esi == end) {
                break;
            }
        }
    }
    CALL(Lockable_Leave, 0x5f34a8);
    return result;
}
