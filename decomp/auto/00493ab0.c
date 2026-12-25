#include "../types/win_app.h"

/* what WINAPP_GET_SETTINGS fills in, in the original's stack frame */
typedef struct {
    uint8_t unknown_00[0x10];
    String title;               /* 0x10 */
    String class_name;          /* 0x20 */
    uint8_t unknown_30[8];      /* 0x30 */
    uint32_t style;             /* 0x38 */
} WindowSettings;

/* Text_Release written out, on the text pointer as a word read from the frame */
#define RELEASE_TEXT(word)                              \
    do {                                                \
        uint32_t text = (word);                         \
        if (text != 0) {                                \
            uint8_t *block = (uint8_t *)(text - 1);     \
            uint8_t users = *block;                     \
            if (users == 0 || users == 0xff)            \
                CALL(Mem_Free, block);                  \
            else                                        \
                *block = (uint8_t)(users - 1);          \
        }                                               \
    } while (0)

#define TEXT_WORD(string) (*(volatile uint32_t *)&(string).text)

/* an empty string in the frame, the allocator byte is junk from the stack */
static void init_string(volatile uint8_t *string, uint8_t allocator) {
    *string = allocator;
    CALL(String_Tidy, (String *)string, 0);
}

/* Creates the window, runs the program and tears the window down. */
GAME_FN(0x493ab0, THISCALL, void, WinApp_ThreadMain, (uint8_t *self)) {
    volatile WindowSettings *settings = (volatile WindowSettings *)guest_frame();
    WinApp *app = (WinApp *)(self - 4);    /* self is the Thread base */

    if (VCALL(app, 0x10))
        return;

    init_string((volatile uint8_t *)&settings->title, ORIG_STACK(uint8_t, 0xf));
    init_string((volatile uint8_t *)&settings->class_name, ORIG_STACK(uint8_t, 0xf));
    settings->style = 0x10ca0000;

    if (VCALL(app, WINAPP_GET_SETTINGS, &settings->title)) {
        CALL(String_Tidy, &settings->class_name, 1);
        RELEASE_TEXT(TEXT_WORD(settings->title));
        return;
    }

    if (CALL(Window_Create, app->window, &settings->title, 0)) {
        CALL(String_Tidy, &settings->class_name, 1);
        CALL(String_Tidy, &settings->title, 1);
        return;
    }

    if (VCALL(app, 0x18)) {
        CALL(String_Tidy, &settings->class_name, 1);
        RELEASE_TEXT(TEXT_WORD(settings->title));
        return;
    }

    volatile uint8_t *in_main_loop = self + offsetof(WinApp, in_main_loop) - 4;

    CALL(ThreadTable_AddApp, app);
    CALL(WindowHandlers_AddForCurrentThread, app);

    *in_main_loop = 1;
    VCALL(app, WINAPP_MAIN_LOOP);
    *in_main_loop = 0;
    VCALL(app, 0x1c);

    WIN32(SendMessageA, app->hwnd, 2, 0, 0);    /* WM_DESTROY */

    CALL(WindowHandlers_RemoveForCurrentThread, app);
    CALL(ThreadTable_RemoveApp, app);
    CALL(WinApp_Finish, app);

    RELEASE_TEXT(TEXT_WORD(settings->class_name));
    uint32_t title = TEXT_WORD(settings->title);
    volatile uint32_t *class_name = (volatile uint32_t *)&settings->class_name.text;
    class_name[0] = 0;    /* text, length, room */
    class_name[1] = 0;
    class_name[2] = 0;
    RELEASE_TEXT(title);
}
