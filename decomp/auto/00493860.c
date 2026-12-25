#include "../types/win_app.h"

/* destructor: `this` is the thread sub-object, the WinApp starts four bytes below it */
GAME_FN(0x493860, THISCALL, uint32_t, WinApp_Destruct, (uint32_t *self)) {
    WinApp *app = (WinApp *)((uint8_t *)self - 4);
    uint32_t thread = (uint32_t)self;

    app->vtbl = ADDR(WinApp_Vtable);
    app->thread_vtbl = ADDR(WinApp_ThreadVtable);
    CALL_THIS(WinApp_ThreadVtable[2], self);
    CALL(WinApp_CountDown);
    CALL(Window_Destroy, app->window);
    return CALL(Thread_Destroy, thread - 4 != 0 ? thread : 0);
}
