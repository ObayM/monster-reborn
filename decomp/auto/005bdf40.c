#include "../decomp.h"

/* formats/copies a string, expanding a "%s" placeholder with the resolved string at arg */
GAME_FN(0x5bdf40, CDECLCALL, void, Format_ExpandString, (char *dst, uint32_t fmt, uint32_t arg)) {
    uint32_t s = fmt;
    uint32_t a;

    dst[0] = '\0';
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }
    a = arg;
    if ((a & 0xfffe0000u) == 0) {
        a = CALL(Dialog_Text, a);
    }
    if (s != 0) {
        char c = *(char *)s;
        while (c != '\0') {
            if (c == '%' && *(char *)(s + 1) == 's') {
                dst[0] = '\0';
                CALL(StrCat_5bde70, dst, a);
                CALL(StrCat_5bde70, dst, s + 2);
                return;
            }
            dst[0] = c;
            dst++;
            s++;
            c = *(char *)s;
        }
        dst[0] = '\0';
    }
}
