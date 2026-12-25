#include "../decomp.h"

/* runs EnumWindows with callback at WindowFinder_OnWindow, returning non-zero if it succeeded */
GAME_FN(0x544710, THISCALL, int32_t, WindowFinder_EnumWindows, (uint32_t self)) {
    uint32_t ok = WIN32(EnumWindows, AT_WindowFinder_OnWindow, self);
    return ok != 0;
}
