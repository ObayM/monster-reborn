#include "../decomp.h"

/* constructor: sets vtables, constructs two sub-objects at +4 and +0x14, clears four flag bytes */
GAME_FN(0x493780, THISCALL, void *, WinApp_Construct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(MessageHandler_Vtable);
    CALL(Thread_Init, (char *)self + 4);
    CALL(Window_Construct, (char *)self + 0x14);
    FIELD(uint32_t, self, 0) = ADDR(WinApp_Vtable);
    FIELD(uint32_t, self, 4) = ADDR(WinApp_ThreadVtable);
    FIELD(uint8_t, self, 0x87) = 0;
    FIELD(uint8_t, self, 0x84) = 0;
    FIELD(uint8_t, self, 0x85) = 0;
    FIELD(uint8_t, self, 0x86) = 0;
    CALL(WinApp_CountUp);
    return self;
}
