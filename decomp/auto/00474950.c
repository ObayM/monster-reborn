#include "../types/deck_windows.h"

/* Deletes the window, and frees its memory when the delete flag is set. */
GAME_FN(0x474950, THISCALL, uint32_t, WarningWindow_Delete, (WarningWindow *self, uint32_t flags)) {
    CALL(WarningWindow_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
