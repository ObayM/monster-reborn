#include "../decomp.h"

/* scanf's text to float or double */
GAME_FN(0x5c74bd, CDECLCALL, void, fassign_5c74bd, (int is_double, uint32_t *to, const char *text)) {
    uint32_t value[2];
    if (is_double) {
        CALL_CDECL(0x5cd30b, value, text);
        to[0] = value[0];
        to[1] = value[1];
    } else {
        CALL_CDECL(0x5cd338, value, text);
        to[0] = value[0];
    }
}
