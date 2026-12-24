#include "../decomp.h"

/* printf's %e, %f and %g */
GAME_FN(0x5c77ad, CDECLCALL, uint32_t, cfltcvt_5c77ad, (const double *value, char *to, int format, int digits, int capitals)) {
    if (format == 'e' || format == 'E') return CALL_CDECL(0x5c74fb, value, to, digits, capitals);
    if (format == 'f') return CALL_CDECL(0x5c761e, value, to, digits);
    return CALL_CDECL(0x5c771a, value, to, digits, capitals);
}
