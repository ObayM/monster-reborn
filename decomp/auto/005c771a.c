#include "../decomp.h"

/* the C runtime's _cftog: printf's %g, as %e or %f depending on the exponent */
GAME_FN(0x5c771a, CDECLCALL, uint32_t, Cftog_5c771a, (uint32_t *value, char *out, int digits, uint32_t caps)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(sub_5cd3dc, value[0], value[1], &num, text);
    int before = num.point - 1;
    char *p = out + (num.sign == '-');
    CALL(FormatDigits_5cd365, p, digits, &num);
    int exponent = num.point - 1;
    if (exponent < -4 || exponent >= digits) return CALL(FormatFloatStr_5c755c, out, digits, caps, &num, 1);
    if (before < exponent) {   /* rounding made it one digit longer */
        while (*p++) {}
        p[-2] = 0;
    }
    return CALL(FormatFixed_5c7673, out, digits, &num, 1);
}
