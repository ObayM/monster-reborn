#include "../decomp.h"

/* calls a registration routine passing a callback address */
GAME_FN(0x494090, CDECLCALL, uint32_t, sub_494090, (void)) {
    return CALL(sub_5c387c, AT_InitOnce_4940a0);
}
