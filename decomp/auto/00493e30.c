#include "../types/win_app.h"

/* clears the running flag; for the main program it also shuts every program down */
GAME_FN(0x493e30, THISCALL, void, WinApp_Finish, (WinApp *self)) {
    if (self == WinApp_Main) {
        CALL(WinApp_CloseAll);
    }
    self->running = 0;
}
