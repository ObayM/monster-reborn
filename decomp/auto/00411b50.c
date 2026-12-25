#include "../decomp.h"

static uint32_t str_len_411b50(uint32_t p)
{
    uint32_t n = 0;
    while (*(uint8_t *)(p + n) != 0) {
        ++n;
    }
    return n;
}

static uint32_t string_find_pattern_411b50(uint32_t self, uint32_t pat)
{
    return CALL(String_Find, self, pat, 0, str_len_411b50(pat));
}

/* an inlined find, which unlike String_Find reports an empty pattern at 0 */
static uint32_t find_sub_411b50(uint32_t self, uint32_t pat)
{
    uint32_t plen = str_len_411b50(pat);
    uint32_t len, max, cur, hit;

    if (plen == 0) {
        return 0;
    }
    len = FIELD(uint32_t, self, 8);
    if (len == 0 || plen > len) {
        return String_NoPosition;
    }

    max = len + 1 - plen;
    cur = FIELD(uint32_t, self, 4);
    hit = CALL(Mem_FindByte, cur, (int32_t)*(signed char *)pat, max);

    while (hit != 0) {
        uint32_t i = 0;
        while (i < plen && *(uint8_t *)(hit + i) == *(uint8_t *)(pat + i)) {
            ++i;
        }
        if (i == plen) {
            return hit - FIELD(uint32_t, self, 4);
        }

        max = max - (hit - cur) - 1;
        cur = hit + 1;
        hit = CALL(Mem_FindByte, cur, (int32_t)*(signed char *)pat, max);
    }

    return String_NoPosition;
}

/* Checks for a second copy, reads the command line options and runs the program. */
GAME_FN(0x411b50, STDCALL, uint32_t, App_Main,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint8_t *f = (uint8_t *)guest_frame();   /* the game keeps pointers to these locals */
    uint32_t str = (uint32_t)(f + 4);

    CALL(WinApp_SaveStartArgs, param_1, param_2, param_3, param_4);

    CALL(SingleInstance_Construct, (uint32_t)(f + 0x1c));
    if ((uint8_t)CALL(SingleInstance_IsRunning, (uint32_t)(f + 0x1c)) != 0) {
        uint8_t tmp = ORIG_STACK(uint8_t, 0x1b);

        guest_shift(-12);   /* ebx, ebp and edi are only saved in here */
        f[4] = tmp;
        CALL(String_Tidy, str, 0);

        CALL(String_AssignN, str, param_3, str_len_411b50(param_3));

        if (string_find_pattern_411b50(str, 0x5eb7a4) != String_NoPosition) {
            CALL(Display_SetEmulationOnly, 1);
        }
        if (string_find_pattern_411b50(str, 0x5eb7a0) != String_NoPosition) {
            CALL(Display_SetEmulationOnly, 0);
        }
        if (string_find_pattern_411b50(str, STR(0x5eb794, "-nosound")) != String_NoPosition) {
            GAME_VAR(uint8_t, 0x5f2fbc) = 1;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb78c, "-fps")) != String_NoPosition) {
            FPS_IsShown = 1;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb784, "-speedy")) != String_NoPosition) {
            GAME_VAR(uint32_t, 0x5eb618) = 0x3c;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb77c, "-win")) != String_NoPosition) {
            Config_DisplayMode = 0;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb778, "-16")) != String_NoPosition) {
            Config_DisplayMode = 0x10;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb774, "-24")) != String_NoPosition) {
            Config_DisplayMode = 0x18;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb770, "-32")) != String_NoPosition) {
            Config_DisplayMode = 0x20;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb768, "-Ljpn")) != String_NoPosition) {
            Config_Language = 0;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb760, "-Leng")) != String_NoPosition) {
            Config_Language = 1;
        }
        if (string_find_pattern_411b50(str, STR(0x5eb758, "-Lger")) != String_NoPosition) {
            Config_Language = 2;
        }

        if (find_sub_411b50(str, STR(0x5eb750, "-Lfra")) != String_NoPosition) {
            Config_Language = 3;
        }
        if (find_sub_411b50(str, STR(0x5eb748, "-Lita")) != String_NoPosition) {
            Config_Language = 4;
        }
        if (find_sub_411b50(str, STR(0x5eb740, "-Lspa")) != String_NoPosition) {
            Config_Language = 5;
        }

        {
            uint32_t data = FIELD(uint32_t, str, 4);
            if (data != 0) {
                uint8_t ref = *(uint8_t *)(data - 1);
                if (ref == 0 || ref == 0xff) {
                    CALL(Mem_Free, data - 1);
                } else {
                    *(uint8_t *)(data - 1) = (uint8_t)(ref - 1);
                }
            }
        }

        guest_shift(12);
        CALL(WinApp_Construct, (uint32_t)(f + 0x28));
        FIELD(uint32_t, f, 0x28) = ADDR(App_Vtable);
        FIELD(uint32_t, f, 0x2c) = ADDR(GameThread_Vtable);
        CALL_THIS(GAME_VAR(uint32_t, 0x5da6dc), (uint32_t)(f + 0x28));
        CALL(WinApp_Destruct, (uint32_t)(f + 0x2c));
    }

    CALL(Mutex_Destruct, (uint32_t)(f + 0x1c));
    return 0;
}
