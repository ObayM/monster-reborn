#include "../decomp.h"

/* registers a callback/object at GlobalArray_Destroy with the runtime at 0x5c387c */
GAME_FN(0x54dbd0, CDECLCALL, uint32_t, sub_54dbd0, (void)) {
    return CALL(sub_5c387c, (uint32_t)AT_GlobalArray_Destroy);
}
