#include "../decomp.h"

/* registers a callback function pointer by passing it to 0x5c387c */
GAME_FN(0x490920, CDECLCALL, uint32_t, sub_490920, (void)) {
    return CALL(sub_5c387c, AT_LazyInit_490930);
}
