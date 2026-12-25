#include "../decomp.h"

/* turns a code page string ("ACP"/"OCP"/explicit) into a number, asking the system for "ACP" and "OCP" */
GAME_FN(0x5c98ea, CDECLCALL, uint32_t, Locale_GetCodePage, (char *s)) {
    uint8_t buf[8];
    uint32_t type;

    if (s == NULL || *s == '\0' || CALL(Crt_StrCmp, s, STR(0x5de568, "ACP")) == 0) {
        type = 0x1004;
    } else if (CALL(Crt_StrCmp, s, STR(0x5de564, "OCP")) != 0) {
        return CALL(Atoi_Parse, s);
    } else {
        type = 0xb;
    }

    if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a54), type, buf, 8) == 0) {
        return 0;
    }
    return CALL(Atoi_Parse, buf);
}
