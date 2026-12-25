#include "../decomp.h"

/* Keeps the WinMain arguments and remembers the current folder. */
GAME_FN(0x493fb0, CDECLCALL, uint32_t, WinApp_SaveStartArgs, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    WinApp_Instance = a;
    WinApp_PrevInstance = b;
    WinApp_CommandLine = c;
    WinApp_ShowCommand = d;
    return CALL(Path_UpdateCurrentDir, a, b, c, d);
}
