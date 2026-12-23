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
    return CALL_THIS(0x4127a0, self, pat, 0, str_len_411b50(pat));
}

static uint32_t find_sub_411b50(uint32_t self, uint32_t pat)
{
    uint32_t plen = str_len_411b50(pat);
    uint32_t npos = GAME_VAR(uint32_t, 0x5da354);
    uint32_t len;
    uint32_t data;
    uint32_t max;
    uint32_t cur;
    uint32_t first;
    uint32_t hit;

    if (plen == 0) {
        return npos;
    }
    len = FIELD(uint32_t, self, 8);
    if (len == 0 || plen > len) {
        return npos;
    }

    data = FIELD(uint32_t, self, 4);
    max = len + 1 - plen;
    cur = data;
    first = (uint32_t)(int32_t)*(signed char *)pat;
    hit = CALL_CDECL(0x5c3d10, cur, first, max);

    while (hit != 0) {
        uint32_t i = 0;
        while (i < plen) {
            if (*(uint8_t *)(hit + i) != *(uint8_t *)(pat + i)) {
                break;
            }
            ++i;
        }
        if (i == plen) {
            return hit - data;
        }

        max = max - (hit - cur) - 1;
        cur = hit + 1;
        hit = CALL_CDECL(0x5c3d10, cur, first, max);
    }

    return npos;
}

/* Parses command-line/options and initializes sound, video, and language settings. */
GAME_FN(0x411b50, STDCALL, uint32_t, InitOptions_411b50,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint8_t *f = (uint8_t *)guest_frame();   /* the game keeps pointers to these locals */
    uint32_t str = (uint32_t)(f + 4);

    CALL_CDECL(0x493fb0, param_1, param_2, param_3, param_4);

    CALL_THIS(0x55db10, (uint32_t)(f + 0x1c));
    if ((uint8_t)CALL_THIS(0x55dcb0, (uint32_t)(f + 0x1c)) != 0) {
        uint8_t tmp = ORIG_STACK(uint8_t, 0x1b);

        guest_shift(-12);   /* ebx, ebp and edi are only saved in here */
        f[4] = tmp;
        CALL_THIS(0x402850, str, 0);

        CALL_THIS(0x412b10, str, param_3, str_len_411b50(param_3));

        if (string_find_pattern_411b50(str, 0x5eb7a4) != GAME_VAR(uint32_t, 0x5da354)) {
            CALL_CDECL(0x4a8360, 1);
        }
        if (string_find_pattern_411b50(str, 0x5eb7a0) != GAME_VAR(uint32_t, 0x5da354)) {
            CALL_CDECL(0x4a8360, 0);
        }
        if (string_find_pattern_411b50(str, 0x5eb794) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint8_t, 0x5f2fbc) = 1;
        }
        if (string_find_pattern_411b50(str, 0x5eb78c) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint8_t, 0x5f2fbe) = 1;
        }
        if (string_find_pattern_411b50(str, 0x5eb784) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb618) = 0x3c;
        }
        if (string_find_pattern_411b50(str, 0x5eb77c) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb610) = 0;
        }
        if (string_find_pattern_411b50(str, 0x5eb778) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb610) = 0x10;
        }
        if (string_find_pattern_411b50(str, 0x5eb774) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb610) = 0x18;
        }
        if (string_find_pattern_411b50(str, 0x5eb770) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb610) = 0x20;
        }
        if (string_find_pattern_411b50(str, 0x5eb768) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 0;
        }
        if (string_find_pattern_411b50(str, 0x5eb760) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 1;
        }
        if (string_find_pattern_411b50(str, 0x5eb758) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 2;
        }

        if (find_sub_411b50(str, 0x5eb750) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 3;
        }
        if (find_sub_411b50(str, 0x5eb748) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 4;
        }
        if (find_sub_411b50(str, 0x5eb740) != GAME_VAR(uint32_t, 0x5da354)) {
            GAME_VAR(uint32_t, 0x5eb614) = 5;
        }

        {
            uint32_t data = FIELD(uint32_t, str, 4);
            if (data != 0) {
                uint8_t ref = *(uint8_t *)(data - 1);
                if (ref == 0 || ref == 0xff) {
                    CALL_CDECL(0x54a2d0, data - 1);
                } else {
                    *(uint8_t *)(data - 1) = (uint8_t)(ref - 1);
                }
            }
        }

        guest_shift(12);
        CALL_THIS(0x493780, (uint32_t)(f + 0x28));
        FIELD(uint32_t, f, 0x28) = 0x5da6d8;
        FIELD(uint32_t, f, 0x2c) = 0x5da6ac;
        CALL_THIS(GAME_VAR(uint32_t, 0x5da6dc), (uint32_t)(f + 0x28));
        CALL_THIS(0x493860, (uint32_t)(f + 0x2c));
    }

    CALL_THIS(0x54d450, (uint32_t)(f + 0x1c));
    return 0;
}
