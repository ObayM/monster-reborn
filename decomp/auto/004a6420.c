#include "../decomp.h"

/* destructor-like teardown: reset vtable, call helpers, free the global library handle */
GAME_FN(0x4a6420, THISCALL, void, DirectInput_Destruct, (uint32_t *self)) {
    *self = ADDR(DirectInput_Vtable);
    CALL(DirectInput_ReleaseBoth, self);
    CALL(Com_ReleaseThread);
    if (DirectInput_Dll != 0) {
        WIN32(FreeLibrary, DirectInput_Dll);
        DirectInput_Dll = 0;
    }
}
