/* Program entry, window settings, activation */
#include "../types/win_app.h"

/* Window message handler that mutes the sound while the window is inactive. */
GAME_FN(0x411b10, THISCALL, uint32_t, Game_OnActivate, (uint8_t *self, uint32_t arg0, uint32_t event_id, uint32_t activated, uint32_t arg3)) {
    if (event_id == 0x86) {
        uint32_t audible = activated;
        uint8_t was_audible = self[0x1060];
        uint8_t now_audible = (audible != 0) ? 1 : 0;
        audible = (audible & 0xffffff00u) | now_audible;
        self[0x1060] = now_audible;
        if (now_audible != was_audible) {
            CALL(Music_SetAudible, audible);
        }
    }
    return 0;
}

/* guest stack memory, the game keeps pointers to these locals */
typedef struct MainFrame {
    uint8_t unused_00[4];
    String options;             /* 0x04  the command line */
    uint8_t unused_14[8];
    uint8_t instance[0xc];      /* 0x1c  holds the mutex that marks a running copy */
    WinApp app;                 /* 0x28 */
} MainFrame;
_Static_assert(offsetof(MainFrame, instance) == 0x1c && offsetof(MainFrame, app) == 0x28, "MainFrame");

/* strlen on a guest pointer */
static uint32_t text_length(uint32_t text)
{
    uint32_t n = 0;
    while (*(uint8_t *)(text + n) != 0) {
        ++n;
    }
    return n;
}

static uint32_t find_option(String *options, uint32_t pattern)
{
    return CALL(String_Find, options, pattern, 0, text_length(pattern));
}

/* an inlined find, which unlike String_Find reports an empty pattern at 0 */
static uint32_t find_option_inline(String *options, uint32_t pattern)
{
    uint32_t pattern_length = text_length(pattern);

    if (pattern_length == 0) {
        return 0;
    }
    uint32_t length = options->length;
    if (length == 0 || pattern_length > length) {
        return String_NoPosition;
    }

    uint32_t limit = length + 1 - pattern_length;
    uint32_t from = (uint32_t)options->text;
    uint32_t hit = CALL(Mem_FindByte, from, (int32_t)*(signed char *)pattern, limit);

    while (hit != 0) {
        uint32_t i = 0;
        while (i < pattern_length && *(uint8_t *)(hit + i) == *(uint8_t *)(pattern + i)) {
            ++i;
        }
        if (i == pattern_length) {
            return hit - (uint32_t)options->text;
        }

        limit = limit - (hit - from) - 1;
        from = hit + 1;
        hit = CALL(Mem_FindByte, from, (int32_t)*(signed char *)pattern, limit);
    }

    return String_NoPosition;
}

/* lets go of the string's buffer: the byte in front of the text counts the other users */
static void Buffer_Release(uint32_t text)
{
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* Checks for a second copy, reads the command line options and runs the program. */
GAME_FN(0x411b50, STDCALL, uint32_t, App_Main,
        (uint32_t instance, uint32_t prev_instance, uint32_t cmd_line, uint32_t show))
{
    MainFrame *frame = (MainFrame *)guest_frame();
    String *options = &frame->options;

    CALL(WinApp_SaveStartArgs, instance, prev_instance, cmd_line, show);

    CALL(SingleInstance_Construct, frame->instance);
    if ((uint8_t)CALL(SingleInstance_IsRunning, frame->instance) != 0) {
        uint8_t alloc = ORIG_STACK(uint8_t, 0x1b);

        guest_shift(-12);   /* ebx, ebp and edi are only saved in here */
        frame->options.alloc = alloc;
        CALL(String_Tidy, options, 0);

        CALL(String_AssignN, options, cmd_line, text_length(cmd_line));

        if (find_option(options, ADDR(App_OptEmulation)) != String_NoPosition)
            CALL(Display_SetEmulationOnly, 1);
        if (find_option(options, ADDR(App_OptHardware)) != String_NoPosition)
            CALL(Display_SetEmulationOnly, 0);
        if (find_option(options, STR(0x5eb794, "-nosound")) != String_NoPosition)
            Audio_Disabled = 1;
        if (find_option(options, STR(0x5eb78c, "-fps")) != String_NoPosition)
            FPS_IsShown = 1;
        if (find_option(options, STR(0x5eb784, "-speedy")) != String_NoPosition)
            Game_FrameTime = 0x3c;
        if (find_option(options, STR(0x5eb77c, "-win")) != String_NoPosition)
            Config_DisplayMode = 0;
        if (find_option(options, STR(0x5eb778, "-16")) != String_NoPosition)
            Config_DisplayMode = 0x10;
        if (find_option(options, STR(0x5eb774, "-24")) != String_NoPosition)
            Config_DisplayMode = 0x18;
        if (find_option(options, STR(0x5eb770, "-32")) != String_NoPosition)
            Config_DisplayMode = 0x20;
        if (find_option(options, STR(0x5eb768, "-Ljpn")) != String_NoPosition)
            Config_Language = 0;
        if (find_option(options, STR(0x5eb760, "-Leng")) != String_NoPosition)
            Config_Language = 1;
        if (find_option(options, STR(0x5eb758, "-Lger")) != String_NoPosition)
            Config_Language = 2;
        if (find_option_inline(options, STR(0x5eb750, "-Lfra")) != String_NoPosition)
            Config_Language = 3;
        if (find_option_inline(options, STR(0x5eb748, "-Lita")) != String_NoPosition)
            Config_Language = 4;
        if (find_option_inline(options, STR(0x5eb740, "-Lspa")) != String_NoPosition)
            Config_Language = 5;

        Buffer_Release((uint32_t)options->text);

        guest_shift(12);
        CALL(WinApp_Construct, &frame->app);
        frame->app.vtbl = ADDR(App_Vtable);
        frame->app.thread_vtbl = ADDR(GameThread_Vtable);
        CALL_THIS(GAME_VAR(uint32_t, ADDR(App_Vtable) + WINAPP_START), &frame->app);
        CALL(WinApp_Destruct, &frame->app.thread_vtbl);
    }

    CALL(Mutex_Destruct, frame->instance);
    return 0;
}

/* byte getter at offset 0x5 */
GAME_FN(0x412040, THISCALL, uint8_t, Thread_GetFlag5, (uint8_t *self)) {
    return self[5];
}

/* makes the game object on the stack, runs its second method and destroys it. Its address ends up in globals,
 * so it sits where the original had it */
GAME_FN(0x412050, CDECLCALL, uint32_t, App_RunGame, (void))
{
    uint32_t game = guest_frame() + 4;
    uint32_t *obj = (uint32_t *)CALL(Game_Construct, game);
    obj[1] = CALL(ThreadTable_GetApp);
    VCALL(obj, 0x04);
    return CALL(Game_Destruct, game);
}

/* assigns src to a std::string, reusing or replacing its buffer the way the original's assign does */
static void StrAssign(String *s, const char *src) {
    uint32_t len = 0;
    while (src[len]) len++;
    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    uint8_t *text = (uint8_t *)s->text;
    uint8_t users = text ? text[-1] : 0;
    int copy = 1;
    int grow = 0;
    if (text && users != 0 && users != 0xff) {
        if (len == 0) {
            text[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, s, 0);
            copy = 0;
        } else {
            grow = 1;
        }
    } else {
        if (len == 0) {
            CALL(String_Tidy, s, 1);
            copy = 0;
        } else {
            uint32_t room = s->room;
            if (room > 0x1f || room < len) {
                CALL(String_Tidy, s, 1);
                grow = 1;
            }
        }
    }
    if (!copy) return;
    if (grow) {
        CALL(String_Grow, s, len);
    }
    uint8_t *dst = (uint8_t *)s->text;
    for (uint32_t i = 0; i < len; i++) dst[i] = (uint8_t)src[i];
    s->length = len;
    dst = (uint8_t *)s->text;
    dst[len] = 0;
}

/* sets window title / class name strings and window size 800x600, style 0xca0000 */
GAME_FN(0x4120c0, STDCALL, uint32_t, App_GetWindowSettings, (uint32_t self)) {
    StrAssign((String *)self, (const char *)STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"));
    StrAssign((String *)(self + 0x10), (const char *)STR(0x5eb7a8, "YUGIOHAPPLICATION"));
    FIELD(uint32_t, self, 0x20) = 800;
    FIELD(uint32_t, self, 0x24) = 600;
    FIELD(uint32_t, self, 0x28) = 0xca0000;
    return 0;
}

/* base destructor, then frees the enclosing object when asked for and returns it */
GAME_FN(0x412220, THISCALL, uint32_t, GameThread_Delete, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x412250, self);
    if (flags & 1) {
        CALL(Mem_Free, self - 1);
    }
    return (uint32_t)(self - 1);
}
