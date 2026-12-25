#include "../decomp.h"

/* the C runtime's _cftoe: printf's %e */
GAME_FN(0x5c74fb, CDECLCALL, char *, Cftoe_5c74fb, (uint32_t *value, char *out, int digits, uint32_t caps)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(sub_5cd3dc, value[0], value[1], &num, text);
    CALL(FormatDigits_5cd365, out + (num.sign == '-') + (digits > 0), digits + 1, &num);
    CALL(FormatFloatStr_5c755c, out, digits, caps, &num, 0);
    return out;
}
