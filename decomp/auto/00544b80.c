#include "../decomp.h"

/* Sets up a font on the sub-object at this+0x28 from a font-id (0..5, else default name) */
GAME_FN(0x544b80, THISCALL, void, Font_SetFaceByIndex, (uint32_t self, uint32_t idx)) {
    uint32_t obj[4];
    uint32_t sub = self + 0x28;
    const char *s;
    uint32_t len;
    uint32_t i;
    uint32_t r;
    char *p;

    FIELD(uint8_t, obj, 0) = (uint8_t)idx;
    CALL(String_Tidy, (uint32_t)obj, 0);

    switch (idx) {
    case 0: s = (const char *)STR(0x5ecb04, "Courier New"); break;
    case 1: s = (const char *)STR(0x5ecafc, "Arial"); break;
    case 2: s = (const char *)ADDR(Font_FaceMSName); break;
    case 3: s = (const char *)ADDR(Font_MSGothicFaceName); break;
    case 4: s = (const char *)STR(0x5ecad0, "MS Mincho"); break;
    case 5: s = (const char *)STR(0x5ecac4, "MS PMincho"); break;
    default: s = (const char *)ADDR(String_Blank); break;
    }
    len = 0;
    while (s[len] != 0) len++;

    r = CALL(String_Reserve, (uint32_t)obj, len, 1) & 0xff;
    if (r != 0) {
        char *dst = (char *)obj[1];
        for (i = 0; i < len; i++) dst[i] = s[i];
        CALL(String_SetLength, (uint32_t)obj, len);
    }

    p = (char *)obj[1];
    if (p == 0) p = (char *)ADDR(String_Empty);
    r = CALL(String_CompareSub, sub, 0, FIELD(uint32_t, sub, 8), (uint32_t)p, obj[2]);
    if (r == 0) {
        CALL(String_Tidy, (uint32_t)obj, 1);
    } else {
        char *q;
        CALL(String_AssignSub, sub, (uint32_t)obj, 0, String_NoPosition);
        q = (char *)obj[1];
        if (q != 0) {
            uint8_t c = (uint8_t)q[-1];
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, (uint32_t)(q - 1));
            } else {
                q[-1] = (char)(c - 1);
            }
        }
    }
}
