#include "../decomp.h"

/* printf's %e, %f and %g */
GAME_FN(0x5c77ad, CDECLCALL, uint32_t, Crt_FormatFloat, (const double *value, char *to, int format, int digits, int capitals)) {
    if (format == 'e' || format == 'E') return CALL(Crt_Cftoe, value, to, digits, capitals);
    if (format == 'f') return CALL(Crt_FormatFloatFixed, value, to, digits);
    return CALL(Crt_FormatFloatGeneral, value, to, digits, capitals);
}
