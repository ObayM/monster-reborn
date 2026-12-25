#include "../decomp.h"

/* stashes the high byte of the object pointer in the shared string's allocator byte */
GAME_FN(0x540d40, THISCALL, void, CurrentDir_Construct, (void *self)) {
    Path_CurrentDir = (uint8_t)((uintptr_t)self >> 24);
    Path_CurrentDirText = 0;
    Path_CurrentDirLength = 0;
    Path_CurrentDirRoom = 0;
}
