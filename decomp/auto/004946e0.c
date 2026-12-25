#include "../decomp.h"

/* 2 canvas screen, 3 DirectDraw screen, 0 neither. */
GAME_FN(0x4946e0, CDECLCALL, uint32_t, ThreadTable_GetDisplayKind, (void)) {
    if (CALL(ThreadTable_GetCanvasDisplay)) {
        return 2;
    }
    if (CALL(ThreadTable_GetDisplay)) {
        return 3;
    }
    return 0;
}
