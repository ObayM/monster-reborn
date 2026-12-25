#include "../decomp.h"

/* calls FUN_005c387c (cdecl) passing the function pointer at WinApp_DestructMain as its only argument */
GAME_FN(0x4966e0, CDECLCALL, uint32_t, WinApp_RegisterMainExit, (void)) {
    return CALL(Exit_Register, AT_WinApp_DestructMain);
}
