#include "../decomp.h"

/* calls a registration routine passing a callback address */
GAME_FN(0x494090, CDECLCALL, uint32_t, sub_494090, (void)) {
    return CALL_CDECL(0x5c387c, 0x4940a0);
}
