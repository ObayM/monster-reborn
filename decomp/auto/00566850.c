#include "../types/std.h"

/* a second string type, so this copy gets its own stack slot like the original */
typedef struct NameCopy {
    uint32_t alloc;
    uint32_t text;
    uint32_t length;
    uint32_t room;
} NameCopy;

typedef struct Window {
    uint32_t vtbl;              /* 0x00 */
    uint32_t unknown_04;
    uint32_t hwnd;              /* 0x08 */
    uint8_t fullscreen;
    String title;               /* 0x10 */
    String class_name;          /* 0x20 */
    int32_t width;              /* 0x30 */
    int32_t height;
    uint32_t style;             /* 0x38 */
    uint8_t handlers[0x28];     /* 0x3c */
    uint8_t unknown_64[2];
    uint8_t has_menu;           /* 0x66 */
    uint8_t unknown_67;
    uint32_t old_proc;          /* 0x68  the previous window procedure */
} Window;

typedef struct WindowSettings {
    String title;
    String class_name;
    int32_t width;
    int32_t height;
    uint32_t style;
} WindowSettings;

typedef struct WindowClass {    /* WNDCLASSEXA */
    uint32_t size;
    uint32_t style;
    uint32_t wndproc;
    int32_t class_extra;
    int32_t window_extra;
    uint32_t instance;
    uint32_t icon;
    uint32_t cursor;
    uint32_t background;
    uint32_t menu_name;
    uint32_t class_name;
    uint32_t small_icon;
} WindowClass;

typedef struct WindowArea {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} WindowArea;

/* Creates and registers the game window, then hooks its window procedure. */
GAME_FN(0x566850, THISCALL, uint32_t, Window_Create,
        (uint8_t *selfRaw, uint8_t *infoRaw, uint32_t parent)) {
    Window *window = (Window *)selfRaw;
    WindowSettings *settings = (WindowSettings *)infoRaw;
    uint32_t instance = WinApp_Instance;

    window->fullscreen = Window_Fullscreen;
    uint32_t all = String_NoPosition;
    CALL(String_AssignSub, &window->title, &settings->title, 0, all);
    all = String_NoPosition;
    CALL(String_AssignSub, &window->class_name, &settings->class_name, 0, all);
    window->width = settings->width;
    window->height = settings->height;
    window->style = settings->style;

    if (Window_NeedsClass != 0) {
        String name;
        name.alloc = settings->class_name.alloc;    /* the rest of the first word stays unset */
        CALL(String_Tidy, &name, 0);
        all = String_NoPosition;
        CALL(String_AssignSub, &name, &settings->class_name, 0, all);

        /* the string goes by value */
        uint32_t standard = CALL_THIS(AT_WndClass_IsStandard, window,
                                      FIELD(uint32_t, &name, 0), name.text, name.length, name.room);
        if ((uint8_t)standard == 0) {
            Window_NeedsClass = 0;

            WindowClass wc;
            wc.size = sizeof(WindowClass);
            wc.style = 0;
            wc.wndproc = AT_WndProc_Dispatch;
            wc.class_extra = 0;
            wc.window_extra = 0;
            wc.instance = instance;
            uint32_t icon = WIN32(LoadIconA, instance, STR(0x5ecec8, "MAIN"));
            uint32_t small_icon = WIN32(LoadIconA, instance, STR(0x5ecec8, "MAIN"));
            wc.icon = icon;
            wc.small_icon = small_icon;
            wc.cursor = WIN32(LoadCursorA, 0, 0x7f00);      /* IDC_ARROW */
            wc.background = WIN32(GetStockObject, window->unknown_04 == 0 ? 4 : 0);
            wc.menu_name = STR(0x5ecebc, "IDR_MENU");
            if (WIN32(FindResourceA, 0, STR(0x5ecebc, "IDR_MENU"), 4) != 0)
                window->has_menu = 1;
            wc.class_name = (uint32_t)String_Text(&settings->class_name);
            if ((uint16_t)WIN32(RegisterClassExA, &wc) == 0)
                return 1;
        }
    }

    uint32_t child_style = parent != 0 ? 0x40000000u : 0;   /* WS_CHILD */

    if (window->fullscreen != 0) {
        uint32_t screen_width;
        CALL(Screen_GetSize, &screen_width, &infoRaw);      /* the height goes into info's slot */
        uint32_t screen_height = (uint32_t)infoRaw;

        const char *title = String_Text(&settings->title);
        const char *class_name = String_Text(&settings->class_name);
        window->hwnd = WIN32(CreateWindowExA, 0, class_name, title, 0x90000000u,   /* WS_POPUP | WS_VISIBLE */
                             0, 0, screen_width, screen_height, parent, 0, instance, 0);
    } else {
        WindowArea area;
        CALL(Window_AdjustRect, window, &area, settings);

        const char *title = String_Text(&settings->title);
        const char *class_name = String_Text(&settings->class_name);
        int32_t width = area.right - area.left;
        int32_t height = area.bottom - area.top;
        uint32_t style = settings->style | child_style;
        window->hwnd = WIN32(CreateWindowExA, 0, class_name, title, style,
                             0x80000000u, 0x80000000u,      /* CW_USEDEFAULT */
                             width, height, parent, 0, instance, 0);
    }

    if (window->hwnd == 0)
        return 1;

    if (window->fullscreen != 0 || window->width != 0) {
        if (window->fullscreen == 0 && window->width != 0 && window->height != 0) {
            CALL(Screen_GetSize, &parent, &infoRaw);        /* both arguments' slots are reused */
            int32_t x = (int32_t)(parent - window->width) >> 1;
            int32_t y = (int32_t)((uint32_t)infoRaw - window->height) >> 1;
            CALL(Window_SetPos, window, x, y);
        }
        if (window->width != 0 && window->height != 0)
            WIN32(ShowWindow, window->hwnd, 5);             /* SW_SHOW */
    }

    WIN32(SetFocus, window->hwnd);
    WIN32(SetWindowLongA, window->hwnd, -21, window);       /* GWL_USERDATA */

    {
        NameCopy name;
        NameCopy *source = (NameCopy *)&settings->class_name;

        *(uint8_t *)&name = (uint8_t)source->alloc; /* the rest of the word stays unset */
        name.text = 0;
        name.length = 0;
        name.room = 0;

        uint32_t limit = String_NoPosition;
        uint32_t length = source->length;
        uint32_t count = length;
        uint32_t copied = length;
        if (limit < count) {
            count = limit;
            copied = limit;
        }

        if ((uint32_t)&name == (uint32_t)source) {
            if (count != 0) {
                CALL(String_ThrowOutOfRange);
            }
            CALL(Str_Unshare, &name);

            uint32_t rest = name.length - count;
            uint32_t removed = (rest < limit) ? rest : limit;

            if (removed != 0) {
                uint32_t dst = name.text + count;
                uint32_t from = dst + removed;
                uint32_t bytes = rest - removed;
                uint32_t new_len;

                CALL(Mem_MoveBytes, dst, from, bytes);
                new_len = name.length - removed;

                if ((uint8_t)CALL(String_Reserve, &name,
                                       new_len, 0) != 0) {
                    CALL(String_SetLength, &name, new_len);
                }
            }
            CALL(String_Erase, &name, 0, 0);
        } else {
            if (count != 0 && count == length) {
                uint32_t data = (source->text != 0) ? source->text : ADDR(String_Empty);
                if (*(uint8_t *)(data - 1) < 0xfe) {
                    /* the source's buffer is shared: take a reference to it */
                    CALL(String_Tidy, &name, 1);

                    data = (source->text != 0) ? source->text : ADDR(String_Empty);
                    name.text = data;
                    name.length = source->length;
                    name.room = source->room;
                    ++(*(uint8_t *)(data - 1));
                    goto shared;
                }
            }

            if ((uint8_t)CALL(String_Reserve, &name, count, 1) != 0) {
                uint32_t data = (source->text != 0) ? source->text : ADDR(String_Empty);
                uint8_t *dst = (uint8_t *)name.text;
                uint8_t *from = (uint8_t *)data;
                uint32_t i;

                for (i = 0; i < count; ++i) {
                    dst[i] = from[i];
                }
                name.length = copied;
                dst[copied] = 0;
            }
        }

shared:
        uint32_t standard = CALL_THIS(AT_WndClass_IsStandard, (uint32_t)window,
                                       name.alloc, name.text, name.length, name.room);
        if ((uint8_t)standard != 0) {
            uint32_t old = WIN32(SetWindowLongA,
                                    window->hwnd, 0xfffffffcu, AT_WndProc_Dispatch); /* GWL_WNDPROC */
            window->old_proc = old;
        } else {
            window->old_proc = 0;
        }
    }

    CALL(WindowHandlers_Add, window->handlers,
              (uint32_t)window);
    return 0;
}
