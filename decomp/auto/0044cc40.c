#include "../decomp.h"

/* destructor: sets vtable at +0x14, drops a static refcount and deletes the shared object when it hits zero, then calls the base destructor */
GAME_FN(0x44cc40, THISCALL, uint32_t, LifeDisplay_Destruct, (uint32_t self)) {
    FIELD(uint32_t, self, 0x14) = ADDR(NumberFont_Vtable);
    GAME_VAR(int32_t, ADDR(NumberFont_Users)) = GAME_VAR(int32_t, ADDR(NumberFont_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(NumberFont_Users)) == 0) {
        uint32_t obj = (uint32_t)NumberFont_Pictures;
        if (obj != 0) {
            uint32_t vt = FIELD(uint32_t, obj, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x34), obj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
