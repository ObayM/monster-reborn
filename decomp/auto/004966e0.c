#include "../decomp.h"

GAME_FN(0x4966e0, CDECLCALL, uint32_t, WinApp_RegisterMainExit, (void)) {
    return CALL(Exit_Register, AT_WinApp_DestructMain);
}
