#include "../decomp.h"

/* atexit handler: tears down the main app once */
GAME_FN(0x4966f0, CDECLCALL, void, WinApp_DestructMain, (void)) {
    uint8_t flags = WinApp_MainExitGuard;
    if (flags & 1) return;

    uint8_t owns = WinApp_OwnsMain;
    WinApp_MainExitGuard = flags | 1;
    if (!owns) return;

    uint32_t object = WinApp_OwnedMain;
    if (!object) return;

    uint32_t vtable = FIELD(uint32_t, object, 4);
    CALL_THIS(FIELD(uint32_t, vtable, 0x20), object + 4, 1);
}
