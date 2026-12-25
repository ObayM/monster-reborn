#include "../types/win_app.h"

/* constructor: sets vtables, constructs the thread and window sub-objects, clears the flag bytes */
GAME_FN(0x493780, THISCALL, void *, WinApp_Construct, (void *self)) {
    WinApp *app = (WinApp *)self;

    app->vtbl = ADDR(MessageHandler_Vtable);
    CALL(Thread_Init, &app->thread_vtbl);
    CALL(Window_Construct, app->window);
    app->vtbl = ADDR(WinApp_Vtable);
    app->thread_vtbl = ADDR(WinApp_ThreadVtable);
    app->blocking = 0;
    app->in_main_loop = 0;
    app->wait_while_busy = 0;
    app->closing = 0;
    CALL(WinApp_CountUp);
    return self;
}
