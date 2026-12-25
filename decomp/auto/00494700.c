#include "../types/win_app.h"

/* Asks every program to stop and waits for them. */
GAME_FN(0x494700, CDECLCALL, void, WinApp_CloseAll, (void)) {
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
         slot != (ThreadSlot *)(uintptr_t)ThreadTable_Last; slot += 1) {
        WinApp *app = slot->entry->app;
        void *thread = app ? (uint8_t *)app + 4 : NULL;
        VCALL(thread, 0x18);
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    for (;;) {
        uint32_t held = WinApp_OwnedMain;
        int32_t count = (int32_t)CALL(WinApp_GetCount);
        if (count <= (int32_t)((held != 0) + 1)) {
            break;
        }
        WIN32(Sleep, 100);
    }
    WinApp *owned = (WinApp *)(uintptr_t)WinApp_OwnedMain;
    if (owned != NULL) {
        uint8_t owns = WinApp_OwnsMain;
        WinApp_OwnsMain = 0;
        WinApp_OwnedMain = 0;
        if (owns != 0) {
            VCALL((uint8_t *)owned + 4, 0x20, 1);
        }
    }
}
