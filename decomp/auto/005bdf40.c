#include "../decomp.h"

/* formats a string, expanding a "%s" placeholder with another string. Small numbers name a dialog's text */
GAME_FN(0x5bdf40, CDECLCALL, void, Format_ExpandString, (char *dst, uint32_t fmt, uint32_t arg)) {
    uint32_t s = fmt;
    dst[0] = '\0';
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }
    uint32_t a = arg;
    if ((a & 0xfffe0000u) == 0) {
        a = CALL(Dialog_Text, a);
    }
    if (s != 0) {
        char c = *(char *)s;
        while (c != '\0') {
            if (c == '%' && *(char *)(s + 1) == 's') {
                dst[0] = '\0';
                CALL(Text_Append, dst, a);
                CALL(Text_Append, dst, s + 2);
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
