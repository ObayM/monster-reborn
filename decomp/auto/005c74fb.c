#include "../decomp.h"

/* the C runtime's _cftoe: printf's %e */
GAME_FN(0x5c74fb, CDECLCALL, char *, Crt_Cftoe, (uint32_t *value, char *out, int digits, uint32_t caps)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(Float_ToDigitsRecord, value[0], value[1], &num, text);
    CALL(Float_RoundDigits, out + (num.sign == '-') + (digits > 0), digits + 1, &num);
    CALL(Float_FormatExponent, out, digits, caps, &num, 0);
    return out;
}
