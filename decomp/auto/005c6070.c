#include "../decomp.h"

/* the C library's strlen */
GAME_FN(0x5c6070, CDECLCALL, uint32_t, strlen_5c6070, (const char *text)) {
    const char *p = text;
    while (*p) p++;
    return p - text;
}
