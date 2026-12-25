#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, frees object if flag bit 0 set, returns this */
GAME_FN(0x486220, THISCALL, uint32_t, SharedRef_DeleteFileWindow, (uint32_t thisPtr, uint32_t flags)) {
    CALL(SharedRef_DestructFileWindow, thisPtr);
    if (flags & 1) {
        CALL(Mem_Free, thisPtr);
    }
    return thisPtr;
}
