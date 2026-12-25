/* Program object, window messages, per pump tasks */
#include "../types/win_app.h"

GAME_EMPTY_INIT(0x493690, WinApp_StaticInit1)
GAME_EMPTY_INIT(0x4936c0, WinApp_StaticInit2)
GAME_EMPTY_INIT(0x4936f0, WinApp_StaticInit3)
GAME_EMPTY_INIT(0x493720, WinApp_StaticInit4)
GAME_EMPTY_INIT(0x493750, WinApp_StaticInit5)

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

/* pumps messages and dispatches whatever the thread sub-object handles while messages remain */
GAME_FN(0x493800, THISCALL, void, WinApp_MainLoop, (WinApp *self)) {
    while ((uint8_t)CALL(WinApp_PumpMessages, self) != 0) {
        uint32_t *vtbl = (uint32_t *)self->thread_vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0x1c), &self->thread_vtbl, 0x14);
    }
}

/* calls base destructor, optionally frees the enclosing object, returns pointer to it */
GAME_FN(0x493830, THISCALL, uint32_t, WinApp_DeleteThunk, (uint32_t *self, uint32_t flags)) {
    CALL(WinApp_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self - 1);
    }
    return (uint32_t)(self - 1);
}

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

static uint32_t StrLen(const char *text)
{
    uint32_t length = 0;
    while (text[length] != '\0') {
        length++;
    }
    return length;
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t count)
{
    uint32_t i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* assign a literal: share the old buffer, reuse it, or grow a new one */
static void AssignLiteral(String *s, const char *lit)
{
    uint32_t count = StrLen(lit);
    uint32_t room;
    uint8_t *buffer;
    uint8_t users;

    if (count > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    buffer = (uint8_t *)s->text;
    if (buffer != NULL) {
        users = buffer[-1];
        if (users != 0 && users != 0xff) {
            if (count != 0) {
                goto grow;
            }
            buffer[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, s, 0);
            return;
        }
    }

    if (count == 0) {
        CALL(String_Tidy, s, 1);
        return;
    }

    room = s->room;
    if (room > 0x1f || room < count) {
        CALL(String_Tidy, s, 1);
        goto grow;
    }
    goto copy;

grow:
    CALL(String_Grow, s, count);

copy:
    buffer = (uint8_t *)s->text;
    CopyBytes(buffer, (const uint8_t *)lit, count);
    s->length = count;
    buffer = (uint8_t *)s->text;
    buffer[count] = '\0';
}

/* Caption, class name, 640 by 480 and window style. */
GAME_FN(0x4938e0, STDCALL, uint32_t, WinApp_GetDefaultSettings, (uint8_t *obj))
{
    AssignLiteral((String *)obj, (const char *)STR(0x5ec954, "CAPTION"));
    AssignLiteral((String *)(obj + 0x10), (const char *)STR(0x5ec948, "CLASSNAME"));
    FIELD(uint32_t, obj, 0x20) = 640;
    FIELD(uint32_t, obj, 0x24) = 480;
    FIELD(uint32_t, obj, 0x28) = 0xca0000;
    return 0;
}

/* The first program runs on this thread, later ones get their own. */
GAME_FN(0x493a40, THISCALL, uint32_t, WinApp_Start, (WinApp *self)) {
    uint32_t owner = (uint32_t)WinApp_Main;
    uint8_t *thread = (uint8_t *)self + 4;
    if (owner == 0) {
        WinApp_Main = self;
        return VCALL(thread, WINAPP_MAIN_LOOP);
    }
    if (owner == (uint32_t)self) {
        return VCALL(thread, WINAPP_MAIN_LOOP);
    }
    *(volatile int32_t *)&self->result = -1;
    if (VCALL(thread, WINAPP_START) != 0) {
        return 1;
    }
    while (*(volatile uint8_t *)&self->in_main_loop == 0 && *(volatile int32_t *)&self->result < 0) {
        WIN32(Sleep, 100);
    }
    return 0;
}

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

typedef struct Obj {
    uint32_t vtbl;        /* 0x00 */
    uint32_t text_04;     /* 0x04  a counted string's text, the byte in front counts its users */
    uint32_t length_08;   /* 0x08 */
    uint32_t room_0c;     /* 0x0c */
    uint32_t unknown_10;  /* 0x10 */
    uint32_t text_14;     /* 0x14  a counted string's text, the byte in front counts its users */
    uint32_t length_18;   /* 0x18 */
    uint32_t room_1c;     /* 0x1c */
} Obj;
_Static_assert(offsetof(Obj, text_04) == 0x04 &&
               offsetof(Obj, length_08) == 0x08 &&
               offsetof(Obj, room_0c) == 0x0c &&
               offsetof(Obj, text_14) == 0x14 &&
               offsetof(Obj, length_18) == 0x18 &&
               offsetof(Obj, room_1c) == 0x1c, "Obj");

/* releases two reference-counted blocks and clears their pointers/fields */
GAME_FN(0x493ce0, THISCALL, void, WinApp_FreeSettings, (Obj *self)) {
    uint32_t text;
    uint8_t users;

    text = self->text_14;
    if (text != 0) {
        users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    self->text_14 = 0;
    self->length_18 = 0;
    self->room_1c = 0;

    text = self->text_04;
    if (text != 0) {
        users = *(uint8_t *)(text - 1);
        if (users != 0 && users != 0xff) {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            self->text_04 = 0;
            self->length_08 = 0;
            self->room_0c = 0;
            return;
        }
        CALL(Mem_Free, text - 1);
    }
    self->text_04 = 0;
    self->length_08 = 0;
    self->room_0c = 0;
}

/* Returns 0 once the program should stop. */
GAME_FN(0x493d50, THISCALL, uint8_t, WinApp_PumpMessages, (WinApp *self)) {
    uint32_t msg[7];
    if (self->blocking == 0) {
        while (WIN32(PeekMessageA, msg, 0, 0, 0, 1) != 0) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    } else {
        uint32_t result = WIN32(GetMessageA, msg, 0, 0, 0);
        if (result != 0 && result != 0xffffffffu) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    CALL(PumpTasks_RunAll);
    if (self->wait_while_busy != 0) {
        while (self->busy != 0) {
            uint32_t result = WIN32(GetMessageA, msg, 0, 0, 0);
            if (result == 0 || result == 0xffffffffu) break;
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    return self->running;
}

/* clears the running flag; for the main program it also shuts every program down */
GAME_FN(0x493e30, THISCALL, void, WinApp_Finish, (WinApp *self)) {
    if (self == WinApp_Main) {
        CALL(WinApp_CloseAll);
    }
    self->running = 0;
}

/* posts WM_CLOSE to the window if flagged, then calls the base routine */
GAME_FN(0x493e50, THISCALL, uint32_t, WinApp_AskToStop, (char *self)) {
    if (FIELD(uint8_t, self, 0x83) != 0) {
        uint32_t hwnd = FIELD(uint32_t, self, 0x18);
        if (hwnd != 0) {
            WIN32(PostMessageA, hwnd, 0x10, 0, 0);
        }
    }
    return CALL(Thread_AskToStop, self);
}

/* window procedure: handles WM_DESTROY and WM_CLOSE */
GAME_FN(0x493e80, THISCALL, uint32_t, WinApp_WndProc,
        (WinApp *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    if (msg == 2) {
        if (self == WinApp_Main) {
            WIN32(PostQuitMessage, 0);
        }
    } else if (msg == 0x10) {
        if (!self->closing) {
            if (VCALL(self, 0x20) != 0) {
                return 1;
            }
        }
        VCALL(&self->thread_vtbl, 0x18);
        return 1;
    }
    return 0;
}

/* marks the window as closing and sends it WM_CLOSE */
GAME_FN(0x493ee0, THISCALL, uint32_t, WinApp_Close, (WinApp *self)) {
    self->closing = 1;
    return WIN32(SendMessageA, self->hwnd, 0x10, 0, 0);
}

GAME_EMPTY_INIT(0x493f00, ThreadObject_StaticInit1)

/* Registers itself as this thread's current object. */
GAME_FN(0x493f30, THISCALL, void *, ThreadObject_Construct, (void *self)) {
    *(uint32_t *)self = ADDR(ThreadObject_Vtable);
    CALL(ThreadTable_SetThreadObject, self);
    return self;
}

GAME_DELETE(0x493f50, ThreadObject_Delete, ThreadObject_Destruct)

/* sets the object's vtable pointer to ThreadObject_Vtable, then calls a base/cleanup function with the object */
GAME_FN(0x493f70, THISCALL, uint32_t, ThreadObject_Destruct, (uint32_t *self)) {
    *self = ADDR(ThreadObject_Vtable);
    return CALL(ThreadTable_ClearThreadObject, self);
}

GAME_EMPTY_INIT(0x493f80, ThreadObject_StaticInit2)

/* Keeps the WinMain arguments and remembers the current folder. */
GAME_FN(0x493fb0, CDECLCALL, uint32_t, WinApp_SaveStartArgs, (uint32_t instance, uint32_t prev_instance, uint32_t command_line, uint32_t show_command)) {
    WinApp_Instance = instance;
    WinApp_PrevInstance = prev_instance;
    WinApp_CommandLine = command_line;
    WinApp_ShowCommand = show_command;
    return CALL(Path_UpdateCurrentDir, instance, prev_instance, command_line, show_command);
}

/* calls ThreadTable_GetApp then invokes method at offset 0x50 of the result, forwarding the original argument */
GAME_FN(0x493fe0, CDECLCALL, uint32_t, WindowHandlers_AddForCurrentThread, (uint32_t handler)) {
    uint32_t app = CALL(ThreadTable_GetApp, handler);
    return CALL(WindowHandlers_Add, app + 0x50, handler);
}

/* forwards the first argument to two functions, the second called as a method on the first's result */
GAME_FN(0x494000, CDECLCALL, uint32_t, WindowHandlers_RemoveForCurrentThread, (uint32_t handler)) {
    uint32_t app = CALL(ThreadTable_GetApp, handler);
    return CALL(WindowHandlers_Remove, app + 0x50, handler);
}

/* HWND of this thread's program, 0 if there is none. */
GAME_FN(0x494020, CDECLCALL, uint32_t, WinApp_GetCurrentWindow, (void)) {
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (!app) {
        return 0;
    }
    return app->hwnd;
}

/* returns the byte global at Window_Fullscreen (only AL is written; upper EAX bits are untouched) */
GAME_FN(0x494030, CDECLCALL, uint8_t, Window_GetFullscreen, (void)) {
    return Window_Fullscreen;
}

GAME_EMPTY_INIT(0x494040, PumpTasks_StaticInit)

/* calls one initializer then tail-calls another */
GAME_FN(0x494070, CDECLCALL, uint32_t, PumpTasks_StaticInitList, (void)) {
    CALL(PumpTasks_ConstructList);
    return CALL(PumpTasks_RegisterExit);
}

/* Thunk for a global object's method: sets `this` to the global at PumpTasks_List and tail-calls Vector_Construct. */
GAME_FN(0x494080, CDECLCALL, uint32_t, PumpTasks_ConstructList, (void)) {
    return CALL(Vector_Construct, &PumpTasks_List);
}

/* calls a registration routine passing a callback address */
GAME_FN(0x494090, CDECLCALL, uint32_t, PumpTasks_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PumpTasks_StaticDestruct);
}

/* one-time destruction of the global task list */
GAME_FN(0x4940a0, CDECLCALL, void, PumpTasks_StaticDestruct, (void)) {
    if (!(PumpTasks_ExitGuard & 1)) {
        PumpTasks_ExitGuard |= 1;
        CALL(Vector_Free, &PumpTasks_List);
    }
}

/* a task is alive while the flag byte at offset 4 is still zero */
GAME_FN(0x4940c0, THISCALL, uint32_t, PumpTasks_IsAlive, (uint8_t *self)) {
    return self[4] == 0;
}

/* Drops the dead tasks and runs the others, once per message pump. */
GAME_FN(0x4940d0, CDECLCALL, void, PumpTasks_RunAll, (void)) {
    uint32_t *task = GAME_VAR(uint32_t *, ADDR(PumpTasks_First));
    if (task == GAME_VAR(uint32_t *, ADDR(PumpTasks_Last))) {
        return;
    }
    /* one past the current task, so the rest can be moved down over a dead one */
    uint32_t *after = task + 1;
    do {
        uint32_t alive = CALL(PumpTasks_IsAlive, *task);
        if ((alive & 0xff) == 0) {
            uint32_t *last = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last));
            uint32_t *src = after;
            if (src != last) {
                do {
                    *(uint32_t *)((char *)task + ((char *)src - (char *)after)) = *src;
                    src++;
                } while (src != last);
            }
            GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) - 1;
        } else {
            uint32_t object = *task;
            CALL_THIS(((uint32_t *)*(uint32_t *)object)[1], object);
            task++;
            after++;
        }
    } while (task != GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)));
}

GAME_EMPTY_INIT(0x494140, ThreadTable_StaticInit)
GAME_EMPTY_INIT(0x496690, WinApp_StaticInitMain1)

GAME_FN(0x4966c0, CDECLCALL, uint32_t, WinApp_StaticInitMain, (void)) {
    CALL(WinApp_ConstructMain);
    return CALL(WinApp_RegisterMainExit);
}

/* clears the main app globals */
GAME_FN(0x4966d0, CDECLCALL, void, WinApp_ConstructMain, (void)) {
    WinApp_OwnsMain = 0;
    WinApp_OwnedMain = 0;
}

GAME_FN(0x4966e0, CDECLCALL, uint32_t, WinApp_RegisterMainExit, (void)) {
    return CALL(Exit_Register, AT_WinApp_DestructMain);
}

/* atexit handler: tears down the main app once */
GAME_FN(0x4966f0, CDECLCALL, void, WinApp_DestructMain, (void)) {
    uint8_t flags = WinApp_MainExitGuard;
    if (flags & 1) return;

    uint8_t owns = WinApp_OwnsMain;
    WinApp_MainExitGuard = flags | 1;
    if (!owns) return;

    uint32_t object = WinApp_OwnedMain;
    if (!object) return;

    uint32_t vtable = FIELD(uint32_t, object, 4);
    CALL_THIS(FIELD(uint32_t, vtable, 0x20), object + 4, 1);
}
