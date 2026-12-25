#include "../decomp.h"

static void StrRelease_4109b0(uint32_t p) {
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}

/* tries up to 6 random dummy-file locations until one passes the check, then calls Audio_Init on the chosen path and returns its low byte */
GAME_FN(0x4109b0, CDECLCALL, uint32_t, Audio_InitFiles, (void)) {
    union {
        uint8_t b[0x60];
        uint32_t d[0x18];
    } fr;
    uint8_t flag;
    uint8_t *str = &fr.b[0x00];
    uint8_t *t1 = &fr.b[0x10];
    uint8_t *t2 = &fr.b[0x20];
    uint8_t *obj = &fr.b[0x30];
    int32_t i;
    uint32_t r;
    uint32_t p;

    CALL(GameFile_Construct, (uint32_t)obj);
    str[0] = 0;
    CALL(String_Tidy, (uint32_t)str, 0);
    i = 0;
    for (;;) {
        int32_t v = (int32_t)(((uint32_t)CALL(Language_Get) & 0xffff) + (uint32_t)i);
        uint32_t tmp = CALL(Audio_BuildPath, (uint32_t)t1, (uint32_t)(v % 6));
        CALL(String_AssignSub, (uint32_t)str, tmp, 0, String_NoPosition);
        StrRelease_4109b0(FIELD(uint32_t, t1, 4));
        FIELD(uint32_t, t1, 4) = 0;
        FIELD(uint32_t, t1, 8) = 0;
        FIELD(uint32_t, t1, 12) = 0;
        r = CALL(String_ConcatCStr, (uint32_t)t2, (uint32_t)str, STR(0x5eb678, "/dummy.txt"));
        flag = (uint8_t)(CALL(GameFile_LoadInSearchPaths, (uint32_t)obj, r) == 0);
        StrRelease_4109b0(FIELD(uint32_t, t2, 4));
        FIELD(uint32_t, t2, 4) = 0;
        FIELD(uint32_t, t2, 8) = 0;
        FIELD(uint32_t, t2, 12) = 0;
        if (flag != 0) break;
        i++;
        if (i >= 6) break;
    }

    p = FIELD(uint32_t, str, 4);
    if (p == 0) p = ADDR(String_Empty);
    r = CALL(Audio_Init, p) & 0xff;
    StrRelease_4109b0(FIELD(uint32_t, str, 4));
    FIELD(uint32_t, str, 4) = 0;
    FIELD(uint32_t, str, 8) = 0;
    FIELD(uint32_t, str, 12) = 0;
    CALL(GameFile_Destruct, (uint32_t)obj);
    return r;
}
