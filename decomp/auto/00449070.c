#include "../decomp.h"

/* destructor-like cleanup; deletes the object when flag bit 0 is set, returns this */
GAME_FN(0x449070, THISCALL, uint32_t, SharedRef_DeleteCardGrid, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructNoticeWindow, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
