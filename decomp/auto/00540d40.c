#include "../decomp.h"

/* Stores the high byte of self to Path_CurrentDir and clears the following three dwords */
GAME_FN(0x540d40, THISCALL, void, CurrentDir_Construct, (void *self)) {
    Path_CurrentDir = (uint8_t)((uintptr_t)self >> 24);
    Path_CurrentDirText = 0;
    Path_CurrentDirLength = 0;
    Path_CurrentDirRoom = 0;
}
