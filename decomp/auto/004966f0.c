#include "../decomp.h"

/* one-time initialization guard; invokes a virtual method when armed */
GAME_FN(0x4966f0, CDECLCALL, void, WinApp_DestructMain, (void)) {
    uint8_t flags = WinApp_MainExitGuard;

    if ((flags & 1) == 0) {
        uint8_t new_flags = flags | 1;
        uint8_t enabled = WinApp_OwnsMain;

        WinApp_MainExitGuard = new_flags;

        if (enabled != 0) {
            uint32_t obj = WinApp_OwnedMain;
            if (obj != 0) {
                uint32_t vtable = *(uint32_t *)(obj + 4);
                CALL_THIS(*(uint32_t *)(vtable + 0x20), (void *)(obj + 4), 1);
            }
        }
    }
}
