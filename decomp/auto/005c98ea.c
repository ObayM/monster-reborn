#include "../decomp.h"

/* picks a code page string ("ACP"/"OCP"/explicit) via GetLocaleInfoA-style fn pointer, then passes it to sub_5c4345 */
GAME_FN(0x5c98ea, CDECLCALL, uint32_t, Locale_GetCodePage, (char *s)) {
    char buf[8];
    uint32_t type;
    uint32_t r;

    if (s == NULL || *s == '\0' || CALL(Crt_StrCmp, s, (const char *)STR(0x5de568, "ACP")) == 0) {
        type = 0x1004;
    } else {
        if (CALL(Crt_StrCmp, s, (const char *)STR(0x5de564, "OCP")) != 0) {
            return CALL(Atoi_Parse, s);
        }
        type = 0xb;
    }
    r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a54), type, buf, 8);
    if (r == 0) {
        return 0;
    }
    return CALL(Atoi_Parse, buf);
}
