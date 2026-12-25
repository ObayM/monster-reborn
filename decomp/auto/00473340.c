#include "../decomp.h"

static void copy_bytes_473340(char *dst, const char *src, uint32_t n) {
    while (n) { *dst++ = *src++; n--; }
}

/* builds the two global strings deck_c/overwrite.txt and deck_c/replay_quest.txt (ref-counted string objects) */
GAME_FN(0x473340, THISCALL, void, QuestionWindow_ConstructLayouts, (uint32_t self)) {
    uint8_t hi = (uint8_t)(self >> 24);
    const char *s1 = (const char *)STR(0x5ebecc, "deck_c/overwrite.txt");
    const char *s2 = (const char *)STR(0x5ec64c, "deck_c/replay_quest.txt");
    uint32_t len1 = 0, len2 = 0, cap;
    char *p;
    uint32_t r;

    GAME_VAR(uint8_t, ADDR(QuestionWindow_Layouts)) = hi;
    while (s1[len1]) len1++;
    GAME_VAR(uint32_t, 0x5f334c) = 0;
    GAME_VAR(uint32_t, 0x5f3350) = 0;
    GAME_VAR(uint32_t, 0x5f3354) = 0;
    r = CALL(String_Reserve, ADDR(QuestionWindow_Layouts), len1, 1);
    if (r & 0xff) {
        copy_bytes_473340(GAME_VAR(char *, 0x5f334c), s1, len1);
        GAME_VAR(uint32_t, 0x5f3350) = len1;
        GAME_VAR(char *, 0x5f334c)[len1] = 0;
    }

    GAME_VAR(uint8_t, 0x5f3358) = hi;
    while (s2[len2]) len2++;
    GAME_VAR(uint32_t, 0x5f335c) = 0;
    GAME_VAR(uint32_t, 0x5f3360) = 0;
    GAME_VAR(uint32_t, 0x5f3364) = 0;
    cap = CALL_THIS(AT_String_MaxSize, 0x5f3358);
    if (cap < len2) {
        CALL(String_ThrowLengthError);
    }
    p = GAME_VAR(char *, 0x5f335c);
    if (p != 0 && (uint8_t)p[-1] != 0 && (uint8_t)p[-1] != 0xff) {
        if (len2 == 0) {
            p[-1] = (char)(p[-1] - 1);
            CALL(String_Tidy, 0x5f3358, 0);
            return;
        }
        CALL(String_Grow, 0x5f3358, len2);
        p = GAME_VAR(char *, 0x5f335c);
    } else {
        if (len2 == 0) {
            CALL(String_Tidy, 0x5f3358, 1);
            return;
        }
        r = GAME_VAR(uint32_t, 0x5f3364);
        if (!(r <= 0x1f && r >= len2)) {
            CALL(String_Tidy, 0x5f3358, 1);
            CALL(String_Grow, 0x5f3358, len2);
            p = GAME_VAR(char *, 0x5f335c);
        }
    }
    copy_bytes_473340(p, s2, len2);
    p = GAME_VAR(char *, 0x5f335c);
    GAME_VAR(uint32_t, 0x5f3360) = len2;
    p[len2] = 0;
}
