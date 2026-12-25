#include "../decomp.h"

/* clears flag byte at this+9; if this is the active global object, also runs its teardown at WinApp_CloseAll */
GAME_FN(0x493e30, THISCALL, void, WinApp_Finish, (uint8_t *self)) {
    if (self == (uint8_t *)(uint32_t)WinApp_Main) {
        CALL(WinApp_CloseAll);
    }
    self[9] = 0;
}
