#include "../decomp.h"

/* constructor: sets vtables, lazily creates a shared singleton on first use, clears field 0x20c */
GAME_FN(0x4a6580, THISCALL, void *, DirectKeyboard_Construct, (void *self)) {
    uint32_t old;
    uint8_t flag;
    uint32_t obj;
    uint32_t res;

    CALL(Buttons_Construct, self);
    FIELD(uint32_t, self, 0x208) = ADDR(MessageHandler_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DirectKeyboard_Vtable);
    FIELD(uint32_t, self, 0x208) = ADDR(DirectKeyboard_MessageVtable);

    old = DirectInput_Users;
    DirectInput_Users = old + 1;
    if (old == 0) {
        flag = DirectInput_Owned;
        DirectInput_Owned = 0;
        if (flag != 0) {
            uint32_t prev = DirectInput_Object;
            DirectInput_Object = 0;
            if (prev != 0) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)prev), prev, 1);
            }
        } else {
            DirectInput_Object = 0;
        }
        obj = CALL(Mem_Alloc, 0x10);
        if (obj != 0) {
            res = CALL(DirectInput_Construct, obj);
        } else {
            res = 0;
        }
        DirectInput_Object = res;
        DirectInput_Owned = 1;
    }
    FIELD(uint32_t, self, 0x20c) = 0;
    CALL(DirectKeyboard_Open, self);
    return self;
}
