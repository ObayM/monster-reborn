#include "../decomp.h"

/* forwards to function 0x5c387c with the address of function GlobalString_Release as its argument */
GAME_FN(0x5bf530, CDECLCALL, uint32_t, sub_5bf530, (void)) {
    return CALL(sub_5c387c, AT_GlobalString_Release);
}
