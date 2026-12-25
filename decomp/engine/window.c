/* The window, its class, size and message handlers */
#include "../pixels.h"
#include "../types/win_app.h"

typedef struct ListNode ListNode;

struct ListNode {
    ListNode *next;
    ListNode *prev;
    uint32_t handler;
};

/* message handlers in a list, with the list's lock */
typedef struct HandlerList {
    uint8_t alloc;              /* the empty allocator */
    ListNode *head;
    uint32_t count;
    Lockable lock;
} HandlerList;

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
    HandlerList handlers;       /* 0x3c */
    uint8_t unknown_64;         /* 0x64 */
    uint8_t unknown_65;
    uint8_t has_menu;           /* 0x66 */
    uint8_t unknown_67;
    uint32_t old_proc;          /* 0x68 */
    uint8_t unknown_6c;
} Window;

/* A message handler with a title, a class name and a list of further handlers. */
GAME_FN(0x5665d0, THISCALL, uint32_t *, Window_Construct, (uint32_t *self)) {
    Window *window = (Window *)self;
    uint8_t empty_alloc = 0;    /* the original copies an uninitialized stack byte (an empty std::allocator) */

    window->vtbl = ADDR(MessageHandler_Vtable);
    window->title.alloc = empty_alloc;
    String_Reset(&window->title);
    window->class_name.alloc = empty_alloc;
    String_Reset(&window->class_name);
    window->style = 0x10ca0000;
    window->handlers.alloc = empty_alloc;

    ListNode *head = (ListNode *)CALL(Mem_Alloc, 0xc);
    head->next = head;
    head->prev = head;
    window->handlers.head = head;
    window->handlers.count = 0;
    CALL(Lockable_Construct, &window->handlers.lock);

    window->vtbl = ADDR(Window_Vtable);
    window->unknown_04 = 0;
    window->hwnd = 0;
    window->unknown_64 = 1;
    window->unknown_65 = 0;
    window->has_menu = 0;
    window->unknown_67 = 0;
    window->old_proc = 0;
    window->unknown_6c = 0;
    return self;
}

GAME_DELETE(0x566690, Window_Delete, Window_Destroy)

typedef struct Destroy_Window {
    uint32_t vtbl;              /* 0x00 */
    uint32_t unknown_04;
    uint32_t hwnd;              /* 0x08 */
    uint8_t fullscreen;
    String title;               /* 0x10 */
    String class_name;          /* 0x20 */
    int32_t width;              /* 0x30 */
    int32_t height;
    uint32_t style;             /* 0x38 */
    HandlerList handlers;       /* 0x3c */
} Destroy_Window;

/* tears the window down: unregisters it, closes the handle, empties the handler list and releases the two strings */
GAME_FN(0x5666b0, THISCALL, void, Window_Destroy, (uint32_t *self)) {
    Destroy_Window *window = (Destroy_Window *)self;
    uint8_t *base = (uint8_t *)self;
    uint32_t *list = (uint32_t *)(base + 0x3c);
    uint32_t out_next;
    uint32_t *head, *node, *next;
    uint8_t *users;
    uint8_t share;

    window->vtbl = ADDR(Window_Vtable);
    CALL(WindowHandlers_Remove, list, base);
    if (window->hwnd != 0) {
        WIN32(DestroyWindow, window->hwnd);
        window->hwnd = 0;
    }
    out_next = (uint32_t)list;
    CALL(Lockable_Destruct, (uint8_t *)list + 0xc);
    head = (uint32_t *)list[1];
    node = (uint32_t *)*head;
    while (node != head) {
        next = (uint32_t *)*node;
        CALL(WindowHandlers_RemoveNode, list, &out_next, node);
        node = next;
    }
    CALL(Mem_Free, list[1]);
    list[1] = 0;
    list[2] = 0;

    if (window->class_name.text != 0) {
        users = (uint8_t *)window->class_name.text - 1;
        share = *users;
        if (share == 0 || share == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(share - 1);
        }
    }
    String_Reset(&window->class_name);
    if (window->title.text != 0) {
        users = (uint8_t *)window->title.text - 1;
        share = *users;
        if (share == 0 || share == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(share - 1);
        }
    }
    String_Reset(&window->title);
}

typedef struct Clear_ListNode Clear_ListNode;

struct Clear_ListNode {
    Clear_ListNode *next; /* 0x00 */
    Clear_ListNode *prev; /* 0x04 */
};

typedef struct ClearListObj ClearListObj;

struct ClearListObj {
    uint8_t unknown0[4];    /* 0x00 */
    Clear_ListNode *sentinel;     /* 0x04  the list is a ring through it */
    uint32_t count;         /* 0x08 */
    Lockable lockable;      /* 0x0c */
};
_Static_assert(offsetof(ClearListObj, sentinel) == 0x04 && offsetof(ClearListObj, count) == 0x08 &&
               offsetof(ClearListObj, lockable) == 0x0c, "ClearListObj");

/* frees every node on the handler list, then the sentinel */
GAME_FN(0x5667c0, THISCALL, void, WindowHandlers_Clear, (ClearListObj *self)) {
    Clear_ListNode *sentinel;
    Clear_ListNode *node;

    CALL(Lockable_Destruct, &self->lockable);

    sentinel = self->sentinel;
    node = sentinel->next;
    while (node != sentinel) {
        Clear_ListNode *next = node->next;
        node->prev->next = next;
        next->prev = node->prev;
        CALL(Mem_Free, node);
        self->count--;
        node = next;
    }

    CALL(Mem_Free, self->sentinel);
    self->sentinel = NULL;
    self->count = 0;
}

/* a second string type, so this copy gets its own stack slot like the original */
typedef struct NameCopy {
    uint32_t alloc;
    uint32_t text;
    uint32_t length;
    uint32_t room;
} NameCopy;

typedef struct Create_Window {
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
} Create_Window;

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
    Create_Window *window = (Create_Window *)selfRaw;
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

GAME_FN(0x566c70, CDECLCALL, void, Screen_GetSize, (int32_t *width, int32_t *height)) {
    *width = WIN32(GetSystemMetrics, 0);
    *height = WIN32(GetSystemMetrics, 1);
}

/* moves the window to (x, y) if it has a handle and the flag byte is clear; true when SetWindowPos failed */
GAME_FN(0x566c90, THISCALL, uint32_t, Window_SetPos, (uint8_t *self, int32_t x, int32_t y)) {
    uint32_t hwnd = FIELD(uint32_t, self, 8);
    if (hwnd != 0 && FIELD(uint8_t, self, 0xc) == 0) {
        uint32_t ok = WIN32(SetWindowPos, hwnd, 0, x, y, 0, 0, 5);
        return ok == 0;
    }
    return 0;
}

GAME_FN(0x566cd0, THISCALL, void, Window_SetSize, (void *self, int32_t width, int32_t height)) {
    if (FIELD(int32_t, self, 0x30) != width || FIELD(int32_t, self, 0x34) != height) {
        FIELD(int32_t, self, 0x30) = width;
        FIELD(int32_t, self, 0x34) = height;
        FIELD(uint8_t, self, 0x67) = 1;
    }
}

/* hides the mouse cursor while wanted; when wanted again, only shows it if a screen is there */
GAME_FN(0x566d00, THISCALL, void, Window_HideCursor, (uint8_t *self, uint32_t flag)) {
    uint8_t hide = (uint8_t)flag;
    if (hide == self[0x65]) {
        return;
    }
    self[0x65] = hide;
    if (hide != 0) {
        CALL(Cursor_SetVisible, self, 0);
        return;
    }
    if (Window_Fullscreen != 0 && (uint32_t)CALL(ThreadTable_GetCanvasDisplay) == 0 && (uint32_t)CALL(ThreadTable_GetDisplay) == 0) {
        return;
    }
    CALL(Cursor_SetVisible, self, 1);
}

/* the parts of the window object this function touches */
typedef struct WindowState {
    uint8_t unknown_00[0x08];
    uint32_t hwnd;              /* 0x08 */
    uint8_t is_fullscreen;      /* 0x0c  the style the window has now */
    uint8_t unknown_0d[0x23];
    int32_t client_width;       /* 0x30 */
    int32_t client_height;      /* 0x34 */
    uint32_t windowed_style;    /* 0x38  GWL_STYLE for the windowed mode */
    uint8_t unknown_3c[0x2b];
    uint8_t mode_changed;       /* 0x67 */
} WindowState;

/* Switches the window between fullscreen and windowed style when the global mode flag changed (or the dirty flag at +0x67 is set) */
GAME_FN(0x566d50, THISCALL, void, Window_UpdateMode, (WindowState *self)) {
    uint8_t fullscreen = Window_Fullscreen;
    if (self->is_fullscreen != fullscreen || self->mode_changed != 0) {
        self->is_fullscreen = fullscreen;
        self->mode_changed = 0;
        if (fullscreen == 0) {
            int32_t screen_width, screen_height;
            int32_t rect[4];
            int32_t left, top;
            int32_t client_width = self->client_width;
            int32_t client_height = self->client_height;
            CALL(Screen_GetSize, &screen_width, &screen_height);
            left = (screen_width - client_width) >> 1;
            top = (screen_height - client_height) >> 1;
            rect[2] = client_width + left;
            rect[0] = left;
            rect[3] = client_height + top;
            rect[1] = top;
            CALL(Window_AdjustRect, self, rect, (uint8_t *)self + 0x10);
            WIN32(SetWindowPos, self->hwnd, 0, left, top,
                     rect[2] - rect[0], rect[3] - rect[1], 4);
            WIN32(SetWindowLongA, self->hwnd, 0xfffffff0, self->windowed_style);
            uint32_t menu = WIN32(GetMenu, self->hwnd);
            WIN32(SetMenu, self->hwnd, menu);
            WIN32(ShowWindow, self->hwnd, 5);
            CALL(Input_InitIME);
            return;
        }
        WIN32(SetWindowLongA, self->hwnd, 0xfffffff0, 0x80000000);
        uint32_t menu = WIN32(GetMenu, self->hwnd);
        WIN32(SetMenu, self->hwnd, menu);
        WIN32(ShowWindow, self->hwnd, 5);
        CALL(IME_Disable);
    }
}

/* computes a window rect for a client size, adjusting for the menu bar only if one exists */
GAME_FN(0x566e80, THISCALL, uint32_t, Window_AdjustRect, (uint8_t *self, void *rect, uint8_t *info)) {
    WIN32(SetRect, rect, 0, 0, FIELD(uint32_t, info, 0x20), FIELD(uint32_t, info, 0x24));
    uint32_t style = FIELD(uint32_t, info, 0x28);
    uint32_t menu = 0;
    if (style & 0x80000) {
        if (FIELD(uint8_t, self, 0x66) != 0) {
            menu = 1;
        } else {
            uint32_t hwnd = FIELD(uint32_t, self, 8);
            if (hwnd != 0 && WIN32(GetMenu, hwnd) != 0) {
                menu = 1;
            } else {
                style &= 0xfff7ffff;
            }
        }
    }
    return WIN32(AdjustWindowRect, rect, style, menu & 0xff);
}

/* sets cursor visibility, forcing it hidden while the flag at 0x65 is set */
GAME_FN(0x566f00, THISCALL, void, Cursor_SetVisible, (uint8_t *self, uint32_t arg)) {
    uint8_t visible = (uint8_t)arg;
    if (self[0x65] != 0) {
        visible = 0;
    }
    if (self[0x64] != visible) {
        self[0x64] = visible;
        WIN32(ShowCursor, (uint32_t)visible);
    }
}

static uint32_t name_length(const char *name) {
    uint32_t length = 0;
    while (name[length]) length++;
    return length;
}

static int is_name(const uint8_t *text, uint32_t length, const char *name) {
    uint32_t i;
    if (length != name_length(name)) return 0;
    for (i = 0; i < length; i++) {
        if (text[i] != (uint8_t)name[i]) return 0;
    }
    return 1;
}

/* Whether a string passed by value is one of the standard window class names. Releases its text */
GAME_FN(0x566f30, STDCALL, uint8_t, WndClass_IsStandard, (uint32_t a1, uint8_t *str, uint32_t len, uint32_t a4)) {
    uint32_t *name = STACK_ARGS(uint32_t, 0);   /* the by-value string, which the compares get as this */
    uint32_t standard;

    uint32_t differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecf04, "BUTTON"),
                            name_length((const char *)STR(0x5ecf04, "BUTTON")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecef8, "COMBOBOX"),
                       name_length((const char *)STR(0x5ecef8, "COMBOBOX")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecef0, "EDIT"),
                       name_length((const char *)STR(0x5ecef0, "EDIT")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ec95c, "LISTBOX"),
                       name_length((const char *)STR(0x5ec95c, "LISTBOX")));

    if (!differs) {
        standard = 1;
    } else {
        const uint8_t *text = (const uint8_t *)name[1];
        uint32_t length = name[2];
        standard = is_name(text, length, (const char *)STR(0x5ecee4, "MDICLIENT"))
            || is_name(text, length, (const char *)STR(0x5eced8, "SCROLLBAR"))
            || is_name(text, length, (const char *)STR(0x5eced0, "STATIC"));
    }

    Text_Release((void *)name[1]);
    return standard;
}

/* window proc: dispatches to the object stored in GWL_USERDATA, else DefWindowProcA */
GAME_FN(0x567110, STDCALL, uint32_t, WndProc_Dispatch, (uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    uint32_t obj = WIN32(GetWindowLongA, hwnd, (uint32_t)-0x15);   /* GWL_USERDATA */
    if (obj != 0) {
        return CALL(WindowHandlers_Dispatch, obj + 0x3c, hwnd, msg, wparam, lparam, FIELD(uint32_t, obj, 0x68));
    }
    return WIN32(DefWindowProcA, hwnd, msg, wparam, lparam);
}

/* the part of the window object this handler touches */
typedef struct OnMessage_WindowState {
    uint8_t before_handle[8];
    uint32_t hwnd;                  /* 0x08 */
    uint8_t before_flag[0x60];
    uint8_t is_active;              /* 0x6c */
} OnMessage_WindowState;

/* a default handler for a few window messages, keeping only a flag and the window handle */
GAME_FN(0x567160, THISCALL, uint32_t, Window_OnMessage,
        (uint8_t *self, uint32_t hwndArg, uint32_t msg, uint32_t wparam, uint32_t unused4)) {
    OnMessage_WindowState *window = (OnMessage_WindowState *)self;

    if (msg == 2) {                                 /* WM_DESTROY */
        WIN32(ShowWindow, window->hwnd, 0);
        WIN32(SetWindowLongA, window->hwnd, 0xfffffff0, 0x80000000);    /* GWL_STYLE */
        WIN32(SetWindowPos, hwndArg, 0xfffffffe, 0, 0, 0, 0, 3);    /* HWND_BOTTOM, SWP_NOSIZE|SWP_NOMOVE */
    } else if (msg == 5) {                          /* WM_SIZE */
        if (wparam == 0)
            window->is_active = 0;
        else if (wparam == 1)
            window->is_active = 1;
    } else if (msg == 0x1c) {                       /* WM_ACTIVATEAPP */
        if (wparam != 0)
            window->is_active = 0;
    } else if (msg == 0x82) {                       /* WM_NCDESTROY */
        window->hwnd = 0;
    }
    return 0;
}
_Static_assert(offsetof(Clear_ListNode, next) == 0 && offsetof(Clear_ListNode, prev) == 4, "ListNode");

typedef struct CountedList CountedList;

struct CountedList {
    uint32_t field0; /* 0x00 */
    uint32_t field4; /* 0x04 */
    uint32_t count;  /* 0x08 */
};
_Static_assert(offsetof(CountedList, count) == 8, "CountedList");

/* unlinks a node from a circular doubly linked list, destroys it, and outputs its next link */
GAME_FN(0x567290, THISCALL, uint32_t, WindowHandlers_RemoveNode, (CountedList *self, uint32_t *out_next, Clear_ListNode *node)) {
    Clear_ListNode *next = node->next;

    node->prev->next = node->next;
    node->next->prev = node->prev;

    CALL(Mem_Free, node);

    self->count -= 1;
    *out_next = (uint32_t)next;

    return (uint32_t)out_next;
}

GAME_EMPTY_INIT(0x5672d0, Window_StaticInit)

/* appends a handler object to the circular list of window message handlers */
GAME_FN(0x567300, THISCALL, uint32_t, WindowHandlers_Add, (uint32_t self, uint32_t handler)) {
    uint32_t cs = self + 0xc;
    CALL(Lockable_Enter, cs);
    /* nodes: next, prev, the object that handles messages; head is the list's sentinel */
    uint32_t *head = FIELD(uint32_t *, self, 4);
    uint32_t *tail = (uint32_t *)head[1];
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    uint32_t *next = head;
    if (head == NULL) next = node;
    node[0] = (uint32_t)next;
    if (tail == NULL) tail = node;
    node[1] = (uint32_t)tail;
    head[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != NULL) {
        node[2] = handler;
    }
    FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 1;
    return CALL(Lockable_Leave, cs);
}

/* one entry of the handler list: next, prev, the object it belongs to */
typedef struct HandlerNode {
    struct HandlerNode *next;   /* 0x00 */
    struct HandlerNode *prev;   /* 0x04 */
    uint32_t handler;           /* 0x08  the object the node was registered for */
} HandlerNode;

/* the object that owns the list, so far as this function uses it */
typedef struct Remove_HandlerList {
    uint32_t unknown0;          /* 0x00 */
    HandlerNode *sentinel;      /* 0x04 */
    int32_t count;              /* 0x08 */
    Lockable lock;              /* 0x0c */
} Remove_HandlerList;

/* removes every node of the handler list whose object is the given one */
GAME_FN(0x567360, THISCALL, uint32_t, WindowHandlers_Remove, (uint8_t *self, uint32_t handler)) {
    Remove_HandlerList *list = (Remove_HandlerList *)self;
    CALL(Lockable_Enter, &list->lock);
    for (HandlerNode *node = list->sentinel->next; node != list->sentinel; ) {
        if (node->handler == handler) {
            HandlerNode *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            CALL(Mem_Free, node);
            list->count--;
            node = next;
        } else {
            node = node->next;
        }
    }
    return CALL(Lockable_Leave, &list->lock);
}

/* one entry of the ring of message handlers */
typedef struct Dispatch_HandlerNode Dispatch_HandlerNode;

struct Dispatch_HandlerNode {
    Dispatch_HandlerNode *next;          /* 0x00 */
    uint8_t unknown_04[4];      /* 0x04 */
    void *handler;              /* 0x08  the object whose window proc is called */
};

/* a ring of handlers behind a sentinel, guarded by a critical section */
typedef struct WindowHandlers {
    uint8_t unknown_00[4];      /* 0x00 */
    Dispatch_HandlerNode *sentinel;      /* 0x04 */
    uint8_t unknown_08[4];      /* 0x08 */
    Lockable lockable;          /* 0x0c */
} WindowHandlers;
_Static_assert(offsetof(WindowHandlers, sentinel) == 0x04 && offsetof(WindowHandlers, lockable) == 0x0c,
    "WindowHandlers");

/* passes the message to every handler until one deals with it, otherwise the previous or default window proc */
GAME_FN(0x5673c0, THISCALL, uint32_t, WindowHandlers_Dispatch, (WindowHandlers *self, uint32_t hwnd, uint32_t msg,
    uint32_t wparam, uint32_t lparam, uint32_t prevProc)) {
    Lockable *lockable = &self->lockable;
    Dispatch_HandlerNode *node;
    uint32_t ret;

    CALL(Lockable_Enter, lockable);

    node = self->sentinel->next;
    if (node != self->sentinel) {
        do {
            void *handler = node->handler;
            uint32_t fn = FIELD(uint32_t, FIELD(uint32_t *, handler, 0), 0);
            ret = CALL_THIS(fn, handler, hwnd, msg, wparam, lparam);
            if (ret != 0) {
                CALL(Lockable_Leave, lockable);
                return ret;
            }
            node = node->next;
        } while (node != self->sentinel);
    }

    CALL(Lockable_Leave, lockable);
    if (prevProc != 0)
        return WIN32(CallWindowProcA, prevProc, hwnd, msg, wparam, lparam);
    return WIN32(DefWindowProcA, hwnd, msg, wparam, lparam);
}

GAME_EMPTY_INIT(0x567470, WindowHandlers_StaticInit)
