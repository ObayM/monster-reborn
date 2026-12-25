#include "../types/win_app.h"

/* Creates the window, runs the program and tears the window down. Runs as the thread body,
 * with the Thread base of the program as this. */
GAME_FN(0x493ab0, THISCALL, void, WinApp_ThreadMain, (uint8_t *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    WinApp *app = (WinApp *)(self - 4);
    uint32_t *vtable;
    uint32_t text;
    uint32_t title_text;
    uint8_t users;
    uint8_t *block;

    vtable = *(uint32_t **)app;
    if (CALL_THIS(vtable[4], app) != 0)
        return;

    *(volatile uint8_t *)(frame + 0x10) = ORIG_STACK(uint8_t, 0xf);
    CALL(String_Tidy, (uint32_t *)(frame + 0x10), 0);

    *(volatile uint8_t *)(frame + 0x20) = ORIG_STACK(uint8_t, 0xf);
    CALL(String_Tidy, (uint32_t *)(frame + 0x20), 0);

    *(volatile uint32_t *)(frame + 0x38) = 0x10ca0000;

    vtable = *(uint32_t **)app;
    if (CALL_THIS(vtable[WINAPP_GET_SETTINGS / 4], app, (uint8_t *)(frame + 0x10)) != 0) {
        CALL(String_Tidy, (uint32_t *)(frame + 0x20), 1);
        /* Text_Release, kept written out: the string's text is read from the frame again */
        text = *(volatile uint32_t *)(frame + 0x14);
        if (text != 0) {
            block = (uint8_t *)(text - 1);
            users = *block;
            if (users == 0 || users == 0xff)
                CALL(Mem_Free, block);
            else
                *block = (uint8_t)(users - 1);
        }
        return;
    }

    if (CALL(Window_Create, self + 0x10, (uint8_t *)(frame + 0x10), 0) != 0) {
        CALL(String_Tidy, (uint32_t *)(frame + 0x20), 1);
        CALL(String_Tidy, (uint32_t *)(frame + 0x10), 1);
        return;
    }

    vtable = *(uint32_t **)app;
    if (CALL_THIS(vtable[6], app) != 0) {
        CALL(String_Tidy, (uint32_t *)(frame + 0x20), 1);
        text = *(volatile uint32_t *)(frame + 0x14);
        if (text != 0) {
            block = (uint8_t *)(text - 1);
            users = *block;
            if (users == 0 || users == 0xff)
                CALL(Mem_Free, block);
            else
                *block = (uint8_t)(users - 1);
        }
        return;
    }

    CALL(ThreadTable_AddApp, app);
    CALL(WindowHandlers_AddForCurrentThread, app);

    *(volatile uint8_t *)(self + 0x80) = 1;   /* app->in_main_loop */
    vtable = *(uint32_t **)app;
    CALL_THIS(vtable[WINAPP_MAIN_LOOP / 4], app);
    *(volatile uint8_t *)(self + 0x80) = 0;

    vtable = *(uint32_t **)app;
    CALL_THIS(vtable[7], app);

    WIN32(SendMessageA, *(uint32_t *)(self + 0x18), 2, 0, 0);   /* app->hwnd, WM_DESTROY */

    CALL(WindowHandlers_RemoveForCurrentThread, app);
    CALL(ThreadTable_RemoveApp, app);
    CALL(WinApp_Finish, app);

    text = *(volatile uint32_t *)(frame + 0x24);   /* the class name's text */
    if (text != 0) {
        block = (uint8_t *)(text - 1);
        users = *block;
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, block);
        else
            *block = (uint8_t)(users - 1);
    }

    title_text = *(volatile uint32_t *)(frame + 0x14);
    *(volatile uint32_t *)(frame + 0x24) = 0;
    *(volatile uint32_t *)(frame + 0x28) = 0;
    *(volatile uint32_t *)(frame + 0x2c) = 0;

    if (title_text != 0) {
        block = (uint8_t *)(title_text - 1);
        users = *block;
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, block);
        else
            *block = (uint8_t)(users - 1);
    }
}
