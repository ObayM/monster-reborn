#include "../decomp.h"

/* the C runtime's _cftof: printf's %f */
GAME_FN(0x5c761e, CDECLCALL, char *, Crt_FormatFloatFixed, (uint32_t *value, char *out, int digits)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(Float_ToDigitsRecord, value[0], value[1], &num, text);
    CALL(Float_RoundDigits, out + (num.sign == '-'), num.point + digits, &num);
    CALL(Float_FormatFixedBody, out, digits, &num, 0);
    return out;
}
