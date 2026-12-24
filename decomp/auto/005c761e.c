#include "../decomp.h"

/* the C runtime's _cftof: printf's %f */
GAME_FN(0x5c761e, CDECLCALL, char *, Cftof_5c761e, (uint32_t *value, char *out, int digits)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL_CDECL(0x5cd3dc, value[0], value[1], &num, text);
    CALL_CDECL(0x5cd365, out + (num.sign == '-'), num.point + digits, &num);
    CALL_CDECL(0x5c7673, out, digits, &num, 0);
    return out;
}
