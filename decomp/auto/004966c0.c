#include "../decomp.h"

/* clears global state, then tail-calls the next routine */
GAME_FN(0x4966c0, CDECLCALL, uint32_t, WinApp_StaticInitMain, (void)) {
    CALL(WinApp_ConstructMain);
    return CALL(WinApp_RegisterMainExit);
}
