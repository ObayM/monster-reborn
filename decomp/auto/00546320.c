#include "../decomp.h"

/* registers the callback at InitOnce_546330 with the loader/initializer at 0x5c387c */
GAME_FN(0x546320, CDECLCALL, uint32_t, sub_546320, (void)) {
    return CALL(sub_5c387c, AT_InitOnce_546330);
}
