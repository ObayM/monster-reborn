#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, frees object if flag bit 0 set, returns this */
GAME_FN(0x486220, THISCALL, uint32_t, sub_486220, (uint32_t thisPtr, uint32_t flags)) {
    CALL(SharedRef_Release_4860a0, thisPtr);
    if (flags & 1) {
        CALL(sub_54a2d0, thisPtr);
    }
    return thisPtr;
}
