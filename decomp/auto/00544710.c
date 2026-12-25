#include "../types/window_finder.h"

/* runs EnumWindows with callback at WindowFinder_OnWindow, returning non-zero if it succeeded */
GAME_FN(0x544710, THISCALL, int32_t, WindowFinder_EnumWindows, (WindowFinder *self)) {
    return WIN32(EnumWindows, AT_WindowFinder_OnWindow, self) != 0;
}
