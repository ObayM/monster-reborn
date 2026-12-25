#include "../decomp.h"

/* strlen on a guest pointer */
static uint32_t text_length(uint32_t text)
{
    uint32_t n = 0;
    while (*(uint8_t *)(text + n) != 0) {
        ++n;
    }
    return n;
}

static uint32_t find_option(uint32_t options, uint32_t pattern)
{
    return CALL(String_Find, options, pattern, 0, text_length(pattern));
}

/* an inlined find, which unlike String_Find reports an empty pattern at 0 */
static uint32_t find_option_inline(uint32_t options, uint32_t pattern)
{
    uint32_t pattern_len = text_length(pattern);
    uint32_t length, limit, from, hit;

    if (pattern_len == 0) {
        return 0;
    }
    length = FIELD(uint32_t, options, 8);
    if (length == 0 || pattern_len > length) {
        return String_NoPosition;
    }

    limit = length + 1 - pattern_len;
    from = FIELD(uint32_t, options, 4);
    hit = CALL(Mem_FindByte, from, (int32_t)*(signed char *)pattern, limit);

    while (hit != 0) {
        uint32_t i = 0;
        while (i < pattern_len && *(uint8_t *)(hit + i) == *(uint8_t *)(pattern + i)) {
            ++i;
        }
        if (i == pattern_len) {
            return hit - FIELD(uint32_t, options, 4);
        }

        limit = limit - (hit - from) - 1;
        from = hit + 1;
        hit = CALL(Mem_FindByte, from, (int32_t)*(signed char *)pattern, limit);
    }

    return String_NoPosition;
}

/* Checks for a second copy, reads the command line options and runs the program. */
GAME_FN(0x411b50, STDCALL, uint32_t, App_Main,
        (uint32_t instance, uint32_t prev_instance, uint32_t cmd_line, uint32_t show))
{
    uint8_t *frame = (uint8_t *)guest_frame();   /* the game keeps pointers to these locals */
    uint32_t options = (uint32_t)(frame + 4);

    CALL(WinApp_SaveStartArgs, instance, prev_instance, cmd_line, show);

    CALL(SingleInstance_Construct, (uint32_t)(frame + 0x1c));
    if ((uint8_t)CALL(SingleInstance_IsRunning, (uint32_t)(frame + 0x1c)) != 0) {
        uint8_t alloc_byte = ORIG_STACK(uint8_t, 0x1b);

        guest_shift(-12);   /* ebx, ebp and edi are only saved in here */
        frame[4] = alloc_byte;
        CALL(String_Tidy, options, 0);

        CALL(String_AssignN, options, cmd_line, text_length(cmd_line));

        if (find_option(options, ADDR(App_OptEmulation)) != String_NoPosition) {
            CALL(Display_SetEmulationOnly, 1);
        }
        if (find_option(options, ADDR(App_OptHardware)) != String_NoPosition) {
            CALL(Display_SetEmulationOnly, 0);
        }
        if (find_option(options, STR(0x5eb794, "-nosound")) != String_NoPosition) {
            Audio_Disabled = 1;
        }
        if (find_option(options, STR(0x5eb78c, "-fps")) != String_NoPosition) {
            FPS_IsShown = 1;
        }
        if (find_option(options, STR(0x5eb784, "-speedy")) != String_NoPosition) {
            Game_FrameTime = 0x3c;
        }
        if (find_option(options, STR(0x5eb77c, "-win")) != String_NoPosition) {
            Config_DisplayMode = 0;
        }
        if (find_option(options, STR(0x5eb778, "-16")) != String_NoPosition) {
            Config_DisplayMode = 0x10;
        }
        if (find_option(options, STR(0x5eb774, "-24")) != String_NoPosition) {
            Config_DisplayMode = 0x18;
        }
        if (find_option(options, STR(0x5eb770, "-32")) != String_NoPosition) {
            Config_DisplayMode = 0x20;
        }
        if (find_option(options, STR(0x5eb768, "-Ljpn")) != String_NoPosition) {
            Config_Language = 0;
        }
        if (find_option(options, STR(0x5eb760, "-Leng")) != String_NoPosition) {
            Config_Language = 1;
        }
        if (find_option(options, STR(0x5eb758, "-Lger")) != String_NoPosition) {
            Config_Language = 2;
        }

        if (find_option_inline(options, STR(0x5eb750, "-Lfra")) != String_NoPosition) {
            Config_Language = 3;
        }
        if (find_option_inline(options, STR(0x5eb748, "-Lita")) != String_NoPosition) {
            Config_Language = 4;
        }
        if (find_option_inline(options, STR(0x5eb740, "-Lspa")) != String_NoPosition) {
            Config_Language = 5;
        }

        {
            uint32_t text = FIELD(uint32_t, options, 4);
            if (text != 0) {
                uint8_t users = *(uint8_t *)(text - 1);
                if (users == 0 || users == 0xff) {
                    CALL(Mem_Free, text - 1);
                } else {
                    *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
                }
            }
        }

        guest_shift(12);
        CALL(WinApp_Construct, (uint32_t)(frame + 0x28));
        FIELD(uint32_t, frame, 0x28) = ADDR(App_Vtable);
        FIELD(uint32_t, frame, 0x2c) = ADDR(GameThread_Vtable);
        CALL_THIS(GAME_VAR(uint32_t, ADDR(App_Vtable) + 0x4), (uint32_t)(frame + 0x28));
        CALL(WinApp_Destruct, (uint32_t)(frame + 0x2c));
    }

    CALL(Mutex_Destruct, (uint32_t)(frame + 0x1c));
    return 0;
}
