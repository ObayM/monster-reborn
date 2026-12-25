#include "../decomp.h"

/* destructor: resets vtable pointers, calls a cleanup, releases a global refcounted singleton, then base dtor */
GAME_FN(0x4a6680, THISCALL, uint32_t, DirectKeyboard_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(DirectKeyboard_Vtable);
    FIELD(uint32_t, self, 0x208) = ADDR(DirectKeyboard_MessageVtable);
    CALL(DirectKeyboard_Close, self);
    GAME_VAR(int32_t, ADDR(DirectInput_Users)) = GAME_VAR(int32_t, ADDR(DirectInput_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(DirectInput_Users)) == 0) {
        uint8_t flag = DirectInput_Owned;
        DirectInput_Owned = 0;
        if (flag != 0) {
            void **obj = GAME_VAR(void **, ADDR(DirectInput_Object));
            GAME_VAR(void **, ADDR(DirectInput_Object)) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            GAME_VAR(void **, ADDR(DirectInput_Object)) = NULL;
        }
    }
    return CALL(Buttons_Destruct, self);
}
