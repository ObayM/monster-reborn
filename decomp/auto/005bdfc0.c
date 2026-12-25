#include "../decomp.h"

/* copies a string up to the first "%d", substituting the value and appending the remaining text */
GAME_FN(0x5bdfc0, CDECLCALL, void, Format_PercentD, (uint8_t *dst, uint32_t src, uint32_t value)) {
    uint8_t *s;
    uint8_t c;

    *dst = 0;

    if ((src & 0xfffe0000u) == 0) {
        src = CALL(Dialog_Text, src);
    }

    s = (uint8_t *)src;
    c = *s;

    while (c != 0) {
        if (c == '%' && s[1] == 'd') {
            break;
        }
        *dst = c;
        dst++;
        s++;
        c = *s;
    }

    *dst = 0;

    if (c == 0) {
        return;
    }

    s += 2;

    if (CALL(Language_IsJapanese) != 0) {
        CALL(Text_AppendDecimal, dst, value);
    } else {
        CALL(Text_AppendNumber, dst, value);
    }

    CALL(Text_Append, dst, s);
}
