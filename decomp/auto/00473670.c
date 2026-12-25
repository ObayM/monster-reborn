#include "../types/deck_windows.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x473670, THISCALL, uint32_t, QuestionWindow_Delete, (QuestionWindow *self, uint32_t flags)) {
    CALL(QuestionWindow_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
