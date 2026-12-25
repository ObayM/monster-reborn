#include "../types/win_app.h"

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
