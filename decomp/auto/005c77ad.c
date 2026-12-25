#include "../decomp.h"

/* printf's %e, %f and %g */
GAME_FN(0x5c77ad, CDECLCALL, uint32_t, Crt_FormatFloat, (const double *value, char *out, int format, int digits, int capitals)) {
    if (format == 'e' || format == 'E') return CALL(Crt_Cftoe, value, out, digits, capitals);
    if (format == 'f') return CALL(Crt_FormatFloatFixed, value, out, digits);
    return CALL(Crt_FormatFloatGeneral, value, out, digits, capitals);
}
