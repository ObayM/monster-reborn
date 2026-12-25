#include "../decomp.h"

/* pumps messages and dispatches whatever the embedded object at +0x04 handles while messages remain */
GAME_FN(0x493800, THISCALL, void, WinApp_MainLoop, (uint8_t *self)) {
    if ((uint8_t)CALL(WinApp_PumpMessages, self) != 0) {
        do {
            uint8_t *obj = self + 4;
            uint32_t vtbl = FIELD(uint32_t, self, 4);
            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x1c), obj, 0x14);
        } while ((uint8_t)CALL(WinApp_PumpMessages, self) != 0);
    }
}
