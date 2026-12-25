#include "../decomp.h"

/* Asks every program to stop and waits for them. */
GAME_FN(0x494700, CDECLCALL, void, WinApp_CloseAll, (void)) {
    uint32_t it;
    uint32_t p;
    uint32_t cur;
    uint32_t sub;
    uint8_t flag;

    CALL(Lockable_Enter, 0x5f34a8);
    it = ThreadTable_First;
    while (it != ThreadTable_Last) {
        p = FIELD(uint32_t, FIELD(uint32_t, it, 4), 0);
        sub = p ? p + 4 : 0;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 0x18), sub);
        it += 8;
    }
    CALL(Lockable_Leave, 0x5f34a8);
    for (;;) {
        uint32_t held = WinApp_OwnedMain;
        int32_t n = (int32_t)CALL(WinApp_GetCount);
        if (n <= (int32_t)((held != 0) + 1))
            break;
        WIN32(Sleep, 100);
    }
    cur = WinApp_OwnedMain;
    if (cur != 0) {
        flag = WinApp_OwnsMain;
        WinApp_OwnsMain = 0;
        WinApp_OwnedMain = 0;
        if (flag != 0) {
            uint32_t vt = FIELD(uint32_t, cur, 4);
            CALL_THIS(FIELD(uint32_t, vt, 0x20), cur + 4, 1);
        }
    }
}
